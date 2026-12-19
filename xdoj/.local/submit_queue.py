import datetime
import fcntl
import hashlib
import http.cookiejar
import json
import os
from pathlib import Path
import requests
import time
import traceback

ROOT = Path(__file__).resolve().parent.parent
LOCAL = ROOT / '.local'
BASE = 'http://47.92.139.74/xdoj-ssm/'
STATE = LOCAL / 'queue-state.json'


def stamp():
    return datetime.datetime.now().astimezone().isoformat(timespec='seconds')


def log(event, **values):
    entry = {'time': stamp(), 'event': event, **values}
    with (LOCAL / 'queue-events.jsonl').open('a') as f:
        f.write(json.dumps(entry, ensure_ascii=False) + '\n')
    print(json.dumps(entry, ensure_ascii=False), flush=True)


def save():
    tmp = STATE.with_suffix('.tmp')
    tmp.write_text(json.dumps(state, ensure_ascii=False, indent=2))
    tmp.replace(STATE)
    lines = ['更新：' + stamp(), '状态：' + state['status'],
             '间隔：每道题完成后至少 600 秒；每次提交至少 65 秒。', '']
    for job in state['jobs']:
        lines.append(f"{job['contestTitle']} / {job['problemId']} {job['title']}：{job['status']}" +
                     (f"（提交 {job['submissionId']}）" if job.get('submissionId') else ''))
    if state.get('nextAt'):
        lines.append('\n下一次允许提交时间：' + datetime.datetime.fromtimestamp(state['nextAt']).astimezone().isoformat(timespec='seconds'))
    (ROOT / '提交进度.txt').write_text('\n'.join(lines) + '\n')


def login():
    creds = json.loads((LOCAL / 'credentials.json').read_text())
    r = session.post(BASE + 'user/login.do', data={**creds, 'preferLanguage': 'zh_CN'}, timeout=30)
    r.raise_for_status()
    data = r.json()
    if data.get('error') != 0:
        raise RuntimeError('Login rejected: ' + str(data))
    log('login_ok')


def api(path, data=None):
    for attempt in range(3):
        try:
            r = session.post(BASE + path, data=data or {}, timeout=30)
            r.raise_for_status()
            result = r.json()
            return result
        except (ValueError, requests.RequestException):
            if attempt == 2:
                raise
            login()
            time.sleep(5)


def rows(cid):
    return api(f'submission/results.do?contestId={cid}&userId=26030100003',
               {'page': 1, 'rows': 500, 'sidx': 'id', 'sord': 'desc'})['data']


def wait_until(target):
    state['nextAt'] = target
    save()
    while time.time() < target:
        time.sleep(min(30, target - time.time()))
    state.pop('nextAt', None)
    save()


def candidates(job):
    path = ROOT / job['path']
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != job['sha256']:
        raise RuntimeError('Source changed since validation: ' + job['path'])
    text = raw.decode('utf-8')
    result = [('original', raw, text)]
    if job['problemId'] == 399:
        spaced = text.replace('%s是数字', '%s 是数字').replace('%s是其他字符', '%s 是其他字符')
        digit_spaced = text.replace('%s是数字', '%s 是数字')
        for label, code in [('digit_space', digit_spaced), ('space', spaced)]:
            result.append((label, code.encode(), code))
        for label, code in [('gbk', text), ('gbk_digit_space', digit_spaced), ('gbk_space', spaced)]:
            escaped = code
            for word in ('是数字', '是其他字符'):
                literal = ''.join('\\%03o' % b for b in word.encode('gbk'))
                escaped = escaped.replace(word, literal)
            result.append((label, escaped.encode(), escaped))
    elif job['problemId'] == 426:
        escaped = text
        for word in ('不是三角形', '其他三角形'):
            escaped = escaped.replace(word, ''.join('\\%03o' % b for b in word.encode('gbk')))
        result.append(('gbk', escaped.encode(), escaped))
    return result


def verify_submission(job, sid):
    deadline = time.time() + 600
    while time.time() < deadline:
        for row in rows(job['contestId']):
            if row['id'] == sid and row['judgement'] != 0:
                return row
        time.sleep(10)
    raise RuntimeError(f'Judging timed out for submission {sid}; stopped to avoid duplicate submissions')


def submit(job, payload, code):
    chosen = api('team/selectContest.do', {'contestId': job['contestId']})
    if chosen.get('code') != 0:
        raise RuntimeError('Contest select rejected: ' + str(chosen))
    before = rows(job['contestId'])
    before_id = max((x['id'] for x in before), default=0)
    data = {'solutionType': job['solutionType'], 'contestId': job['contestId'],
            'userId': '26030100003', 'classId': '24CS2005-03',
            'problemId': job['problemId'], 'languageId': 2}
    if job['solutionType'] == 1:
        data['sourceCode'] = code
    state['lastSubmit'] = time.time()
    job['status'] = '提交中'
    job['pendingAfter'] = before_id
    save()
    log('submitting', contestId=job['contestId'], problemId=job['problemId'])
    try:
        # Source fragments use the same multipart form as the browser.
        files = {'sourceFile': (str(job['problemId']) + '.cpp', payload, 'text/plain')}
        r = session.post(BASE + 'submission/submit.do', data=data, files=files, timeout=60)
        r.raise_for_status()
        result = r.json()
        log('submit_response', problemId=job['problemId'], response=result)
        if result.get('code') != 0:
            raise RuntimeError('Submission rejected: ' + str(result))
    except Exception:
        # Recover a possibly successful request without repeating the mutation.
        matches = [x for x in rows(job['contestId']) if x['id'] > before_id and x['problemId'] == job['problemId']]
        if not matches:
            raise
    for _ in range(6):
        matches = [x for x in rows(job['contestId']) if x['id'] > before_id and x['problemId'] == job['problemId']]
        if matches:
            sid = max(x['id'] for x in matches)
            job['submissionId'] = sid
            job.pop('pendingAfter', None)
            job['status'] = '评测中'
            save()
            return sid
        time.sleep(5)
    raise RuntimeError('Could not identify submitted program; stopped to avoid duplicate submissions')


def main():
    state['status'] = '运行中'
    save()
    for job in state['jobs']:
        if job['status'] in ('已通过', '未通过'):
            continue
        existing = rows(job['contestId'])
        accepted = [x for x in existing if x['problemId'] == job['problemId'] and x['judgement'] == 1]
        if accepted:
            job.update(status='已通过', submissionId=max(x['id'] for x in accepted))
            state['lastCompletion'] = time.time()
            save()
            continue
        prior = [x for x in existing if x['problemId'] == job['problemId']]
        if prior and not job.get('submissionId') and job.get('pendingAfter') is None:
            job['status'] = '已有提交，跳过'
            log('skip_existing_submission', problemId=job['problemId'])
            save()
            continue
        if job.get('pendingAfter') is not None:
            matches = [x for x in existing if x['problemId'] == job['problemId'] and x['id'] > job['pendingAfter']]
            if not matches:
                raise RuntimeError('Previous submission outcome unknown; inspect before restarting')
            job['submissionId'] = max(x['id'] for x in matches)
            job.pop('pendingAfter')
            save()
        variants = candidates(job)
        for index, (label, payload, code) in enumerate(variants):
            if index < job.get('nextVariant', 0):
                continue
            if job.get('submissionId') and job['status'] == '评测中':
                sid = job['submissionId']
            else:
                target = max(state.get('lastCompletion', 0) + 605,
                             state.get('lastSubmit', 0) + 65)
                wait_until(target)
                sid = submit(job, payload, code)
            row = verify_submission(job, sid)
            log('judged', contestId=job['contestId'], problemId=job['problemId'], submissionId=sid,
                judgement=row['judgementText'], points=row['points'], variant=label)
            job['judgement'] = row['judgementText']
            if row['judgement'] == 1:
                job['status'] = '已通过'
                job['acceptedVariant'] = label
                if label != 'original':
                    (ROOT/job['path']).write_bytes(payload)
                    job['sha256'] = hashlib.sha256(payload).hexdigest()
                state['lastCompletion'] = time.time()
                save()
                break
            job['status'] = '待重试'
            job['nextVariant'] = index + 1
            # Save the failure detail for inspection without printing test data.
            try:
                detail = session.get(BASE+f'team/viewJudge.do?submissionId={sid}',timeout=30)
                (LOCAL/f'judge-{sid}.html').write_text(detail.text)
            except requests.RequestException:
                pass
            save()
        else:
            job['status'] = '未通过'
            state['lastCompletion'] = time.time()
            save()
    failed = [x for x in state['jobs'] if x['status'] != '已通过']
    state['status'] = '完成' if not failed else '结束，有题目需要修正'
    save()
    log('finished', passed=len(state['jobs']) - len(failed), failed=[x['problemId'] for x in failed])


if __name__ == '__main__':
    lock = (LOCAL/'queue.lock').open('w')
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    state = json.loads(STATE.read_text())
    session = requests.Session()
    jar = http.cookiejar.MozillaCookieJar(str(LOCAL/'cookies.txt'))
    jar.load(ignore_discard=True)
    session.cookies.update(jar)
    try:
        main()
    except Exception as exc:
        state['status'] = '已停止，需要检查'
        state['error'] = str(exc)
        save()
        log('fatal', error=str(exc))
        traceback.print_exc()
        raise

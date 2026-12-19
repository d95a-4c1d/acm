import requests,json,pathlib
root=pathlib.Path(__file__).resolve().parent.parent
base='http://47.92.139.74/xdoj-ssm/'
s=requests.Session();cred=json.loads((root/'.local/credentials.json').read_text())
r=s.post(base+'user/login.do',data={**cred,'preferLanguage':'zh_CN'},timeout=30);r.raise_for_status();assert r.json()['error']==0,r.text
s.cookies.save if hasattr(s.cookies,'save') else None
def api(path,data=None):
 r=s.post(base+path,data=data or {},timeout=30);r.raise_for_status();return r.json()
if __name__=='__main__':
 api('team/selectContest.do',{'contestId':288})
 for name,path in [('contests','contest/list.do'),('history','submission/results.do?contestId=288&userId='+cred['userId']),('problems','contest/problems.do?contestId=288&userId='+cred['userId'])]:
  d=api(path,{'page':1,'rows':500,'sidx':'id','sord':'asc'});(root/f'.local/fifth-{name}.json').write_text(json.dumps(d,ensure_ascii=False,indent=2))
  if name=='contests':print([(x['id'],x['title'],x['running'],x['endTime']) for x in d['data'] if x['id']==288])
  elif name=='history':print('history',[(x['id'],x['problemId'],x['judgementText']) for x in d['data']])
  else:
   print('problems',[(x['id'],x['title'],x['solutionType']) for x in d['data']])
   import pymupdf
   folder=root/'.local/fifth-statements';folder.mkdir(exist_ok=True)
   api('team/selectContest.do',{'contestId':288})
   for p in d['data']:
    r=s.get(base+f"problem/downloadTextFile.do?problemId={p['id']}",timeout=30);r.raise_for_status()
    raw=r.content;(folder/f"{p['id']}.pdf").write_bytes(raw)
    with pymupdf.open(stream=raw,filetype='pdf') as doc:text=''.join(page.get_text() for page in doc)
    (folder/f"{p['id']}.txt").write_text(text)
    print('\nPROBLEM',p['id'],text)

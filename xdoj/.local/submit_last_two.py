import requests,json,pathlib,time,subprocess
root=pathlib.Path(__file__).resolve().parent.parent
base='http://47.92.139.74/xdoj-ssm/'
s=requests.Session()
cred=json.loads((root/'.local/credentials.json').read_text())
r=s.post(base+'user/login.do',data={**cred,'preferLanguage':'zh_CN'},timeout=30);r.raise_for_status();assert r.json()['error']==0,r.text

def api(path,data):
 r=s.post(base+path,data=data,timeout=30);r.raise_for_status();return r.json()
def history():return api('submission/results.do?contestId=191&userId='+cred['userId'],{'page':1,'rows':500,'sidx':'id','sord':'desc'})
h=history();assert len(h['data'])==h['totalCount']
print('history',[(x['problemId'],x['id'],x['judgementText']) for x in h['data'] if x['problemId'] in (510,708)],flush=True)
res=api('team/selectContest.do',{'contestId':191});assert res['code']==0,res
results=[]
for pid in (510,708):
 prior=[x for x in h['data'] if x['problemId']==pid]
 if prior:
  print('existing',pid,[(x['id'],x['judgementText']) for x in prior],flush=True)
  results.append({'problemId':pid,'status':'已有提交，跳过','records':[(x['id'],x['judgementText']) for x in prior]});continue
 src=root/f'第二次上机/{pid}.cpp'
 subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-Werror',str(src),'-o',f'/tmp/xdoj-{pid}'],check=True)
 tests=[('102','2 0'),('4294967295','9 2')] if pid==510 else [('1','162 0'),('5','2050 1108'),('13','16770 12540')]
 for inp,want in tests:
  out=subprocess.run([f'/tmp/xdoj-{pid}'],input=inp,text=True,capture_output=True,check=True).stdout.strip();assert out==want,(pid,out,want)
 data={'solutionType':0,'contestId':191,'userId':cred['userId'],'classId':'24CS2005-03','problemId':pid,'languageId':2}
 with src.open('rb') as f:r=s.post(base+'submission/submit.do',data=data,files={'sourceFile':(src.name,f,'text/plain')},timeout=45)
 r.raise_for_status();print('submitted',pid,r.text,flush=True);assert r.json()['code']==0
 for attempt in range(60):
  current=history();matches=[x for x in current['data'] if x['problemId']==pid]
  if matches:
   row=max(matches,key=lambda x:x['id'])
   if row['judgement']!=0:
    result={k:row[k] for k in ('userId','contestId','problemId','id','judgementText','points','submitTime')};results.append(result);print('judged',json.dumps(result,ensure_ascii=False),flush=True);break
  time.sleep(5)
 else:raise RuntimeError(f'{pid}:评测尚未完成')
 (root/'.local/last-two-results.json').write_text(json.dumps(results,ensure_ascii=False,indent=2))
print('done',flush=True)

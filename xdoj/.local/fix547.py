import sys,json,time,pathlib,subprocess
from fifth_prepare import api,s,base,cred,root
api('team/selectContest.do',{'contestId':288})
h=api('submission/results.do?contestId=288&userId='+cred['userId'],{'page':1,'rows':100,'sidx':'id','sord':'desc'})
print([(x['id'],x['problemId'],x['judgementText'],x['points']) for x in h['data']],flush=True)
last=max(time.mktime(time.strptime(x['submitTime'],'%Y-%m-%d %H:%M:%S')) for x in h['data'])
if time.time()-last<185:raise RuntimeError('Submission interval not reached')
p=root/'第五次上机/547.cpp'
subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-Werror',str(p),'-o','/tmp/fix547'],check=True)
print(subprocess.run(['/tmp/fix547'],input='3 Pro*\nProduct: SP3CLK\n%Product: ignored\n Pro : x \n',text=True,capture_output=True,check=True).stdout,flush=True)
with p.open('rb') as f:
 r=s.post(base+'submission/submit.do',data={'solutionType':0,'contestId':288,'userId':cred['userId'],'classId':'24CS2005-03','problemId':547,'languageId':2},files={'sourceFile':('547.cpp',f,'text/plain')},timeout=30)
r.raise_for_status();print('submit',r.text,flush=True);assert r.json()['code']==0
for _ in range(30):
 h=api('submission/results.do?contestId=288&userId='+cred['userId'],{'page':1,'rows':100,'sidx':'id','sord':'desc'})
 row=max((x for x in h['data'] if x['problemId']==547),key=lambda x:x['id'])
 if row['judgement']:
  result={k:row[k] for k in ('id','problemId','submitTime','judgementText','points')};print(json.dumps(result,ensure_ascii=False),flush=True);(root/'.local/fix547-result.json').write_text(json.dumps(result,ensure_ascii=False));break
 time.sleep(5)

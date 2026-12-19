import urllib.request, urllib.parse, http.cookiejar, pathlib, json
BASE='http://47.92.139.74/xdoj-ssm/'
jar=http.cookiejar.MozillaCookieJar(str(pathlib.Path(__file__).parent/'cookies.txt'));jar.load(ignore_discard=True)
op=urllib.request.build_opener(urllib.request.HTTPCookieProcessor(jar))
def get(path,data=None):
 body=None if data is None else urllib.parse.urlencode(data).encode()
 raw=op.open(BASE+path,body,timeout=30).read()
 try: return raw.decode('utf-8')
 except UnicodeDecodeError: return raw.decode('gb18030')
if __name__=='__main__':
 for cid in (191,286,283):
  print(cid,get('team/selectContest.do',{'contestId':cid}))
  pathlib.Path(f'.local/problems-{cid}.html').write_text(get('team/problems.do'))

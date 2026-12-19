from pathlib import Path
import subprocess,random,fnmatch,json
root=Path(__file__).resolve().parent.parent
for p in (root/'第五次上机').glob('*.cpp'):
 subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror',str(p),'-o',f'/tmp/fifth-{p.stem}'],check=True)
cnt=0
def check(pid,inp,want):
 global cnt
 got=subprocess.run([f'/tmp/fifth-{pid}'],input=inp,text=True,capture_output=True,check=True,timeout=3).stdout
 assert got==want,(pid,inp,got,want)
 cnt+=1
check(4,'ls -a -l -a documents -b\n','-a -b -l\n')
check(4,'ls\n','no\n')
check(4,'ls -w 10 -x -w 15\n','-w -x\n')
check(73,'a5b3aba13b4\n','aaaaabbbabaaaaaaaaaaaaabbbb\n')
check(74,'[(d+f)*{}2]\n','yes\n');check(74,'[(2+3))\n','no\n')
check(80,'L 1\nHELLOWorld\n','2\n');check(80,'L 0\nHELLOWorld\n','3\n')
check(81,'Hello\n1\n5\nHelloWorld\nHiHiHelloHiHi\nGrepIsAGreatTool\nHELLO\nHELLOisNOTHello\n','HelloWorld\nHiHiHelloHiHi\nHELLOisNOTHello\n')
check(109,'aQWERsdfg7654!@#$hjklTUIO3210X98aY\n','sdfghjkla!#$0123456789@EIOQRTUWXYa\n')
check(547,'6 Pro*\nProduct: SP3CLK\n%YSS: 18227\nYSS: 18232\nflagLEO: 1\nACSp3Clk: CNT\ninpXys2000A: /input/xys2000A/\n','Product: SP3CLK\n')
check(547,'2 A?\n A : 1 \n AB : 2 \n','AB: 2\n');check(547,'1 Z*\nABC: x\n','not found!\n')
check(556,'1234abc7654321[][]79869hewl98765\n','1234\n7654321\n98765\n')
check(556,'1287a1b123c321d121e00\n','1\n123\n321\n')
check(676,'Abc# 2xyz\n','Nop# 2klm\n')
check(685,'*dgjk* %&* *df78dg 88**\n','   %&7888dddfggjk\n')
r=random.Random(42)
for _ in range(100):
 text=''.join(r.choice('abAB09 *') for _ in range(50))
 check(685,text+'\n',''.join(sorted(text.replace('*','')))+'\n')
 check(109,text+'\n',''.join(c for c in text[1:] if c>text[0])+text[0]+''.join(sorted(c for c in text[1:] if c<=text[0]))+'\n')
 keys=[''.join(r.choice('abcABC') for _ in range(r.randint(1,8))) for _ in range(10)]
 pat=''.join(r.choice('abcABC?*') for _ in range(r.randint(1,6)))
 want=''.join(k+': v\n' for k in keys if fnmatch.fnmatchcase(k,pat)) or 'not found!\n'
 check(547,'10 '+pat+'\n'+''.join(' '+k+' : v \n' for k in keys),want)
print('Passed',cnt,'checks')
(root/'.local/fifth-validation.json').write_text(json.dumps({'checks':cnt,'status':'passed'}))

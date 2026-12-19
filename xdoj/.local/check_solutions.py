from pathlib import Path
import subprocess, math, random, json
root=Path(__file__).resolve().parent.parent
out=root/'.local/bin';out.mkdir(exist_ok=True)
wrappers={33:'#include <stdio.h>\ndouble function(int);\nint main(void) { int n; scanf("%d", &n); printf("%f\\n", function(n)); return 0; }\n',392:'#include <stdio.h>\nint compare(int,int);\nint main(void) { int n, a[100]; scanf("%d", &n); for (int i=0;i<n;++i) scanf("%d", &a[i]); for(int i=0;i<n;++i) for(int j=i+1;j<n;++j) if(compare(a[j],a[i])>0) { int t=a[i];a[i]=a[j];a[j]=t; } for(int i=0;i<n;++i) printf("%d%c",a[i],i==n-1?\'\\n\':\' \'); return 0; }\n',464:'#include <stdio.h>\nvoid printFactorial(int);\nint main(void) { int n; scanf("%d", &n); printFactorial(n); return 0; }\n'}
for folder in ('第二次上机','第三次上机','第四次上机'):
 for src in sorted((root/folder).glob('*.cpp')):
  pid=int(src.stem)
  compiled=src
  if pid in wrappers:
   compiled=out/f'{pid}.cpp';compiled.write_text(wrappers[pid]+src.read_text())
  subprocess.run(['g++','-std=c++17','-O2','-Wall','-Wextra','-Werror',str(compiled),'-o',str(out/str(pid))],check=True,capture_output=True)

def run(pid,s):
 return subprocess.run([str(out/str(pid))],input=s,text=True,capture_output=True,check=True,timeout=3).stdout
checks=0
def check(pid,s,expected):
 global checks
 actual=run(pid,s)
 assert actual.strip()==str(expected).strip(),(pid,s,actual,expected)
 checks+=1
cases={97:[('', ' '.join('abcdefghijklmnopqrstuvwxyz')+'\n'+' '.join(reversed('abcdefghijklmnopqrstuvwxyz')))],116:[('100','50.00'),('200','104.50'),('329.75','193.83'),('110','55.00'),('210','110.00')],399:[('R','r'),('!','!是其他字符'),('6','6是数字')],400:[('5','10'),('1','0'),('100001','0')],426:[('1 2 3','不是三角形'),('3 4 5','6'),('7 4 5','其他三角形')],427:[('1 -2 1','1.0'),('1 -3 2','2.0 1.0'),('4 2 5','no')],429:[('80000','8000.0'),('800000','39500.0')],507:[('AaBbC1234!','3 2 4')],510:[('102','2 0'),('4294967295','9 2')],708:[('1','162 0'),('5','2050 1108'),('13','16770 12540')],38:[('131','5'),('24','no'),('0','0')],39:[('4 3\n11 13 121\n407 72 88\n23 58 1\n134 30 62','1 1 72'),('2 2\n1 4\n3 2','no')],40:[('6\n23 15 4 18 35 11','no'),('5\n2 6 8 4 10','2')],75:[('5 4\n0 1 0 2 8 3 4 8 5 9 12 14 10 6 7 1 15 3 6 10','0 2\n1 2\n2 1\n3 2\n4 1\n5 1\n6 2\n7 1\n8 2\n9 1\n10 2\n12 1\n14 1\n15 1')],83:[('2 3\n1 5 3\n3 2 4','3 1\n2 5\n4 3')],239:[('4','1\n1 1\n1 2 1\n1 3 3 1')],382:[('2 3\n1 5 3\n3 2 4','3 4\n5 2\n1 3')],393:[('86714','129409')],394:[('5\n2 7 5 8 9','7'),('6\n2 7 5 8 9 10','7')],402:[('A2c&','a*C@'),('%3Ua','@*uA'),('0 W@','*@w@')],491:[('3\n3\n1 2 3\n0 4 5\n0 0 6\n2\n1 0\n-8 2\n3\n1 2 3\n1 4 5\n0 -1 6','YES\nNO\nNO')],517:[('11\n0 9 9 9 1 1 1 1 1 8 7','0 1 7 8 9')],622:[('4\n2 5\n3 0\n5 4\n4 3','2 5 4 3'),('6\n1 2\n3 8\n5 0\n8 5\n4 3\n2 4','1 2 4 3 8 5')],705:[('3 1\n5 9 3 7 6 12 8 2','7 17 15 13'),('3 2\n5 9 3 7 6 12 8 2','20 32')],33:[('5','0.625000')],55:[('2','3.50')],57:[('2','18')],65:[('456','6')],230:[('10','4\n2 3 5 7')],240:[('123','123'),('-456','-456'),('-9223372036854775808','-9223372036854775808')],241:[('F','15'),('0xabcdef','11259375')],390:[('6','1 2 6 24 120 720')],392:[('5\n1 2 3 4 5','4 2 5 3 1')],425:[('50','122106097'),('3','2')],464:[('15','1307674368000'),('-1','Invalid input'),('1001','Invalid input')],625:[('2','a->c\na->b\nc->b')],645:[('5\n12 27 59 40 6','27 59 6 12 40'),('8\n12 69 75 30 45 26 81 53','45 53 69 75 81 12 26 30')],656:[('1','1'),('5','153')],703:[('4\n2 8 6 5','62'),('6\n5 1 2 8 4 1','27')]}
for pid,cs in cases.items():
 for s,e in cs:check(pid,s,e)
for n in (0,1,20,100,1000):check(464,str(n),math.factorial(n))
rng=random.Random(0)
for _ in range(50):
 a=[rng.randrange(1,1000) for _ in range(rng.randrange(2,100))]
 s=str(len(a))+'\n'+' '.join(map(str,a))
 check(394,s, (sorted(a)[(len(a)-1)//2]+sorted(a)[len(a)//2])//2)
 check(645,s,' '.join(map(str,sorted(a,key=lambda x:(x%2==0,x)))))
 check(392,s,' '.join(map(str,sorted(a,key=lambda x:(x%2,-x)))))
 check(703,s,sum(math.lcm(x,y) for x,y in zip(a,a[1:])))
 check(517,s,' '.join(map(str,sorted(set(a)))))
report={'compiled':len(cases),'checks':checks,'status':'passed'}
(root/'.local/validation.json').write_text(json.dumps(report,indent=2))
print(json.dumps(report))

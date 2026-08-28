#include <cstdio>
#include <cctype>

namespace FR
{
    const int SIZE = 1 << 20;
    char buf[SIZE], *p1 = buf, *p2 = buf;
    #define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,SIZE,stdin),p1==p2)?EOF:*p1++)
    int rd(void)
    {
        int x = 0;
        char ch = gc();
        while(!isdigit(ch)) ch = gc();
        while(isdigit(ch)) x = 10 * x + ch - '0', ch = gc();
        return x;
    }
} using FR::rd;

struct nd
{
    nd *ls, *rs;
    int l, r, sum, tag;
};

/*
   ESC   F1 F2 F3 F4  F5 F6 F7 F8  F9 F10 F11 F12   PrtSc  ScrLK  Pause
    `  1  2  3  4  5  6  7  8  9  0  -  = Backspace Insert  Home  Page Up  NumLock  /  *   -
   Tab  q  w  e  r  t  y  u  i  o  p  [  ]   Enter  Delete  End   Page Down       7  8  9   +
CapsLock a  s  d  f  g  h  j  k  l  ;  '  \  Enter        Luogu 5.0              4  5  6   +
  Sihft   z  x  c  v  b  n  m  ,  .  /    Shift              ↑                  1  2  3  Enter
Ctrl  Win  Alt      Space       Alt  Win  Fn  Ctrl       ←  ↓  →              0    .   Enter
*/
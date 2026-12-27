-- P8600 [蓝桥杯 2013 省 B] 连号区间数 (与 CF526F Pudding Monsters 同题)
--
-- 对任意区间 [l, r]，恒有 max(P[l..r]) - min(P[l..r]) >= r - l，
-- 取等当且仅当 [l, r] 是"连号区间"。
--
-- 固定 r，定义 A(l) = (max(P[l..r]) - min(P[l..r])) + l，则 A(l) >= r，
-- 且 A(l) == r 恰好对应好区间。用两个单调栈维护 max / min 随 l 变化时
-- 对 A 的区间加修改，用线段树维护区间最小值及其出现次数，
-- 每个 r 处查询全局最小值计数（应恰为 r）累加进答案，总复杂度 O(n log n)。

def INF : Int := 2000000000

structure Seg where
  val : Array Int
  cnt : Array Nat
  lz  : Array Int

namespace Seg

def mkEmpty (size : Nat) : Seg :=
  { val := Array.replicate size INF
  , cnt := Array.replicate size 0
  , lz  := Array.replicate size 0 }

partial def build (nl nr : Nat) (node : Nat) (s : Seg) : Seg :=
  if nl == nr then
    { s with val := s.val.set! node INF, cnt := s.cnt.set! node 1 }
  else
    let mid := (nl + nr) / 2
    let s1 := build nl mid (2 * node) s
    let s2 := build (mid + 1) nr (2 * node + 1) s1
    let lc := 2 * node
    let rc := 2 * node + 1
    let vl := s2.val[lc]!
    let vr := s2.val[rc]!
    let cl := s2.cnt[lc]!
    let cr := s2.cnt[rc]!
    if vl < vr then
      { s2 with val := s2.val.set! node vl, cnt := s2.cnt.set! node cl }
    else if vr < vl then
      { s2 with val := s2.val.set! node vr, cnt := s2.cnt.set! node cr }
    else
      { s2 with val := s2.val.set! node vl, cnt := s2.cnt.set! node (cl + cr) }

@[inline] def applyAdd (s : Seg) (node : Nat) (d : Int) : Seg :=
  { s with val := s.val.set! node (s.val[node]! + d)
         , lz  := s.lz.set! node (s.lz[node]! + d) }

@[inline] def pushDown (s : Seg) (node : Nat) : Seg :=
  let d := s.lz[node]!
  if d == 0 then s
  else
    let s1 := applyAdd s (2 * node) d
    let s2 := applyAdd s1 (2 * node + 1) d
    { s2 with lz := s2.lz.set! node 0 }

@[inline] def pull (s : Seg) (node : Nat) : Seg :=
  let lc := 2 * node
  let rc := 2 * node + 1
  let vl := s.val[lc]!
  let vr := s.val[rc]!
  let cl := s.cnt[lc]!
  let cr := s.cnt[rc]!
  if vl < vr then
    { s with val := s.val.set! node vl, cnt := s.cnt.set! node cl }
  else if vr < vl then
    { s with val := s.val.set! node vr, cnt := s.cnt.set! node cr }
  else
    { s with val := s.val.set! node vl, cnt := s.cnt.set! node (cl + cr) }

partial def rangeAdd (nl nr : Nat) (node l r : Nat) (d : Int) (s : Seg) : Seg :=
  if r < nl || nr < l then s
  else if l <= nl && nr <= r then
    applyAdd s node d
  else
    let s1 := pushDown s node
    let mid := (nl + nr) / 2
    let s2 := rangeAdd nl mid (2 * node) l r d s1
    let s3 := rangeAdd (mid + 1) nr (2 * node + 1) l r d s2
    pull s3 node

partial def pointSet (nl nr : Nat) (node pos : Nat) (v : Int) (s : Seg) : Seg :=
  if nl == nr then
    { s with val := s.val.set! node v }
  else
    let s1 := pushDown s node
    let mid := (nl + nr) / 2
    let s2 :=
      if pos <= mid then pointSet nl mid (2 * node) pos v s1
      else pointSet (mid + 1) nr (2 * node + 1) pos v s1
    pull s2 node

end Seg

-- 单调栈弹出：栈中元素为 (位置, 取值)，位置严格递增。
partial def popMax (pr : Int) (n : Nat) (stack : List (Nat × Int)) (s : Seg) :
    List (Nat × Int) × Seg :=
  match stack with
  | (idx, v) :: rest =>
      if v <= pr then
        let left := match rest with
          | [] => 0
          | (idx2, _) :: _ => idx2 + 1
        let s' := Seg.rangeAdd 0 (n - 1) 1 left idx (pr - v) s
        popMax pr n rest s'
      else
        (stack, s)
  | [] => (stack, s)

partial def popMin (pr : Int) (n : Nat) (stack : List (Nat × Int)) (s : Seg) :
    List (Nat × Int) × Seg :=
  match stack with
  | (idx, v) :: rest =>
      if v >= pr then
        let left := match rest with
          | [] => 0
          | (idx2, _) :: _ => idx2 + 1
        let s' := Seg.rangeAdd 0 (n - 1) 1 left idx (v - pr) s
        popMin pr n rest s'
      else
        (stack, s)
  | [] => (stack, s)

partial def loop (n : Nat) (p : Array Int) (r : Nat) (s : Seg)
    (maxStack minStack : List (Nat × Int)) (ans : Nat) : Nat :=
  if r >= n then ans
  else
    let pr := p[r]!
    -- 新位置 r 的基准值：窗口 [r, r] 的 max-min = 0，故 A(r) = r
    let s1 := Seg.pointSet 0 (n - 1) 1 r (Int.ofNat r) s
    let (maxStack1, s2) := popMax pr n maxStack s1
    let maxStack2 := (r, pr) :: maxStack1
    let (minStack1, s3) := popMin pr n minStack s2
    let minStack2 := (r, pr) :: minStack1
    let minVal := s3.val[1]!
    let minCnt := s3.cnt[1]!
    let ans1 := if minVal == Int.ofNat r then ans + minCnt else ans
    loop n p (r + 1) s3 maxStack2 minStack2 ans1

def solve (n : Nat) (p : Array Int) : Nat :=
  let size := 4 * (n + 2)
  let s0 := Seg.mkEmpty size
  let s1 := Seg.build 0 (n - 1) 1 s0
  loop n p 0 s1 [] [] 0

-- 按空白字符手动切分 token，避免依赖具体 Lean/Std 版本的 String.split API。
partial def splitWs (s : String) : List String :=
  let rec go (cs : List Char) (cur : List Char) (acc : List String) : List String :=
    match cs with
    | [] =>
        if cur.isEmpty then acc.reverse
        else (String.ofList cur.reverse :: acc).reverse
    | c :: rest =>
        if c.isWhitespace then
          if cur.isEmpty then go rest [] acc
          else go rest [] (String.ofList cur.reverse :: acc)
        else
          go rest (c :: cur) acc
  go s.toList [] []

def main : IO Unit := do
  let stdin ← IO.getStdin
  let contents ← stdin.readToEnd
  let tokens := splitWs contents
  match tokens with
  | nStr :: rest =>
      let n := nStr.toNat!
      let p : Array Int := (rest.take n |>.map (fun s => Int.ofNat s.toNat!)).toArray
      let ans := solve n p
      IO.println ans
  | [] => pure ()

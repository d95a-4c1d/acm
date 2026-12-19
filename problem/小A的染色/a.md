$\large f_{u,i}$ 代表第 $u$ 个节点涂到 $u$ 距离为 $i$ 的点代价，$a_i$ 是题目给的。
$$
\LARGE f_{u,i} = min(\sum_{v\in son_u} f_{v,i-1}, a_i)
$$

另：$f_u$ 代表当前考虑的层到 $u$ 的最小代价, $d$ 为 $u$ 到这一层距离。

$$
\LARGE f_u=min(\sum_{v\in son_u} f_v, d)
$$
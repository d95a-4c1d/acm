
$\large f_{u,j}$ 代表第 $u$ 个节点，子树保留 $j$ 条枝的苹果数。

$$
\LARGE f_{u,j} = \max_{v\in son_u}(f_{u,j},f_{u,j-k-1}+f_{v,k})
$$
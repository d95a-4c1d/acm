记  
$$\text{pref}_i = 1 \oplus 2 \oplus \cdots \oplus i$$

则有
$$\text{pref}_i = 
\begin{cases} 
i, & \text{若 } i \bmod 4 = 0 \\ 
1, & \text{若 } i \bmod 4 = 1 \\ 
i + 1, & \text{若 } i \bmod 4 = 2 \\ 
0, & \text{若 } i \bmod 4 = 3 
\end{cases}$$


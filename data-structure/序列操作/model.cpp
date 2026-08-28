#include <cstdio>
#include <cmath>

class node{
public:
	void check_io(int, int, int);
	int find(int);
	int len(void) { return r - l + 1; }
	node(int, int);

private:
	// 闭区间;  1:开房, 2:退房;  最大一块连续空房; 左边开始最大一块 ; 右边开始最大一块 
	int l, r, tag, sum, lsum, rsum;
	node *lson, *rson;
	void push_down(void);
	void pull_up(void);
	void f(void);
};


int main(void)
{
	int n, m; scanf("%d %d", &n,  &m);
	node *tree = new node(1, n);
	for(int i = 1; i <= m; i++)
	{
		int op; scanf("%d", &op);
		if(op == 2)
		{
			int x, y; scanf("%d %d", &x, &y);
			tree->check_io(x, x + y - 1, op);
		}
		else
		{
			int x; scanf("%d", &x);
			int ans = tree->find(x);
			printf("%d\n", ans);
			if(ans) tree->check_io(ans, ans + x - 1, op);
		}
	}
	return 0;
}

node::node(int L, int R) : l(L), r(R), tag(0)
{
	lsum = rsum = sum = len();
	if(l == r) lson = rson = NULL;
	else
	{
		int m = (l + r) / 2;
		lson = new node(l, m);
		rson = new node(m + 1, r);
	}
}

void node::f(void)
{
	if(tag == 1) sum = lsum = rsum = 0;
	else if(tag == 2) sum = lsum = rsum = len();
}

void node::push_down(void)
{
	if(lson == NULL) return;
	if(!tag) return;
	lson->tag = rson->tag = tag;
	lson->f(), rson->f();
	tag = 0;
}

int max(int a, int b){ return a > b ? a : b; }
int max(int a, int b, int c){ return max(max(a, b), c); }

void node::pull_up(void)
{
	if(lson == NULL) return;
	sum = max(lson->sum, rson->sum, lson->rsum + rson->lsum);
	if(lson->lsum == lson->len()) lsum = lson->lsum + rson->lsum;
	else lsum = lson->lsum;
	if(rson->rsum == rson->len()) rsum = rson->rsum + lson->rsum;
	else rsum = rson->rsum;
}

int node::find(int k)
{
	//printf("[find] %d %d\n", l, r);
	if(l == r) return l;
	push_down();
	if(lson->sum >= k) return lson->find(k);
	if(lson->rsum + rson->lsum >= k)
	{
		//printf("lson->r: %d, lson->rsum: %d\n", lson->r, lson->rsum);
		return lson->r - lson->rsum + 1;
	}
	if(rson->sum >= k) return rson->find(k);
	return 0;
}

void node::check_io(int L, int R, int t)
{
	if(R < l || r < L) return;
	//printf("[check_io] %d: %d %d\n",t, l, r);
	if(L <= l && r <= R)
	{
		tag = t;
		f();
		return;
	}
	push_down();
	lson->check_io(L, R, t);
	rson->check_io(L, R, t);
	pull_up();
}
double function(int n)
{
    if (n == 1)
        return 1;
    return 1 / (1 + function(n - 1));
}

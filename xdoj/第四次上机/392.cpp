int compare(int x, int y)
{
    if (x % 2 != y % 2)
        return y % 2 - x % 2;
    return x - y;
}

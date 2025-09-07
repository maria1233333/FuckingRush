#include <unistd.h>

extern void	print_grid(int grid[4][4]);

int	check_unique(int g[4][4], int row, int col, int num)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (g[row][i] == num || g[i][col] == num)
			return (0);
		i++;
	}
	return (1);
}

int	count_visible(int *b, int dir)
{
	int	i;
	int	max;
	int	c;

	i = (dir == 1) ? 0 : 3;
	max = 0;
	c = 0;
	while (i >= 0 && i < 4)
	{
		if (b[i] > max)
		{
			max = b[i];
			c++;
		}
		i += dir;
	}
	return (c);
}

int	check_views(int g[4][4], int *v)
{
	int	b[4];
	int	r;
	int	c;

	r = -1;
	while (++r < 4)
	{
		c = -1;
		while (++c < 4)
			b[c] = g[r][c];
		if (v[8 + r] != 0 && count_visible(b, 1) != v[8 + r])
			return (0);
		if (v[12 + r] != 0 && count_visible(b, -1) != v[12 + r])
			return (0);
	}
	c = -1;
	while (++c < 4)
	{
		r = -1;
		while (++r < 4)
			b[r] = g[r][c];
		if (v[c] != 0 && count_visible(b, 1) != v[c])
			return (0);
		if (v[4 + c] != 0 && count_visible(b, -1) != v[4 + c])
			return (0);
	}
	return (1);
}

int	is_valid(int g[4][4], int *v)
{
	int	r;
	int	c;

	r = 0;
	while (r < 4)
	{
		c = 0;
		while (c < 4)
		{
			if (g[r][c] == 0)
				return (0);
			c++;
		}
		r++;
	}
	return (check_views(g, v));
}

int	try_position(int g[4][4], int *v, int pos)
{
	int	row;
	int	col;
	int	n;
	int	found;

	if (pos == 16)
	{
		if (is_valid(g, v))
		{
			print_grid(g);
			write(1, "\n", 1);
			return (1);
		}
		return (0);
	}
	row = pos / 4;
	col = pos % 4;
	n = 0;
	found = 0;
	while (++n <= 4)
	{
		if (check_unique(g, row, col, n))
		{
			g[row][col] = n;
			if (try_position(g, v, pos + 1))
				found = 1;
			g[row][col] = 0;
		}
	}
	return (found);
}

int	solve(int g[4][4], int *v)
{
	int	i;
	int	j;

	i = 0;
	while (i < 4)
	{
		j = 0;
		while (j < 4)
		{
			g[i][j] = 0;
			j++;
		}
		i++;
	}
	return (try_position(g, v, 0));
}
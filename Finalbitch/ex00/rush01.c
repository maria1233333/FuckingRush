#include <unistd.h>

int	parse_input(char *str, int *views);
int	solve(int grid[4][4], int *views);

void	print_grid(int grid[4][4])
{
	int		r;
	int		c;
	char	ch;

	r = 0;
	while (r < 4)
	{
		c = 0;
		while (c < 4)
		{
			ch = grid[r][c] + '0';
			write(1, &ch, 1);
			if (c < 3)
				write(1, " ", 1);
			c++;
		}
		write(1, "\n", 1);
		r++;
	}
}

int	main(int argc, char **argv)
{
	int	grid[4][4];
	int	views[16];

	if (argc != 2 || !parse_input(argv[1], views) || !solve(grid, views))
	{
		write(1, "Error\n", 6);
		return (1);
	}
	return (0);
}

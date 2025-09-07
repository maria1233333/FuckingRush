int	parse_input(char *str, int *views)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (str[i] && count < 16)
	{
		while (str[i] == ' ')
			i++;
		if (str[i] >= '0' && str[i] <= '4')
		{
			views[count++] = str[i] - '0';
			i++;
		}
		else
			return (0);
		while (str[i] == ' ')
			i++;
	}
	return (count == 16 && str[i] == '\0');
}

int	is_between(int num1, int num2, int min, int max)
{
	if (num2 && num1)
		return ((num1 >= min && num1 <= max) || (num2 >= min && num2 <= max));
	else if (num1 && (num2 == 0))
		return (num1 >= min && num1 <= max);
	else if ((num1 == 0) && num2)
		return (num2 >= min && num2 <= max);
	else
		return (0);
}

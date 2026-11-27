#include <stdio.h>
#include "search_algos.h"

/**
 * print_array - prints the subarray being searched
 * @array: pointer to the first element
 * @size: number of elements
 */
static void print_array(int *array, size_t size)
{
	size_t i;

	printf("Searching in array: ");
	for (i = 0; i < size; i++)
		printf("%d%s", array[i], i < size - 1 ? ", " : "\n");
}

/**
 * advanced_binary - searches for the first occurrence of a value
 *                   in a sorted array using recursion
 * @array: pointer to the first element of the array
 * @size: number of elements in the array
 * @value: value to search for
 *
 * Return: index of the first occurrence of value, or -1 if not found
 *         or if array is NULL
 */
int advanced_binary(int *array, size_t size, int value)
{
	size_t mid;
	int res;

	if (array == NULL || size == 0)
		return (-1);

	print_array(array, size);
	mid = (size - 1) / 2;

	if (array[mid] < value)
	{
		res = advanced_binary(array + mid + 1, size - mid - 1, value);
		return (res == -1 ? -1 : res + (int)mid + 1);
	}

	/* array[mid] >= value: the first occurrence is at or before mid */
	if (mid == 0)
		return (array[0] == value ? 0 : -1);

	return (advanced_binary(array, mid + 1, value));
}

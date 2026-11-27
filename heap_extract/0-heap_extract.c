#include <stdlib.h>
#include "binary_trees.h"

/**
 * tree_size - counts the nodes of a binary tree
 * @tree: pointer to the root node
 *
 * Return: number of nodes
 */
static size_t tree_size(const heap_t *tree)
{
	if (!tree)
		return (0);
	return (1 + tree_size(tree->left) + tree_size(tree->right));
}

/**
 * get_last_node - finds the last node in level-order
 * @root: pointer to the root node
 * @size: number of nodes in the heap
 *
 * Return: pointer to the last level-order node
 */
static heap_t *get_last_node(heap_t *root, size_t size)
{
	size_t mask = 1;
	heap_t *node = root;

	/* highest set bit of size (1-based index of the last node) */
	while ((mask << 1) <= size)
		mask <<= 1;

	/* follow the remaining bits: 0 -> left, 1 -> right */
	for (mask >>= 1; mask; mask >>= 1)
		node = (size & mask) ? node->right : node->left;
	return (node);
}

/**
 * sift_down - restores the Max Heap property from the root downwards
 * @node: node to start from
 */
static void sift_down(heap_t *node)
{
	heap_t *child;
	int tmp;

	while (node && node->left)
	{
		child = node->left;
		if (node->right && node->right->n > child->n)
			child = node->right;
		if (child->n <= node->n)
			break;
		tmp = node->n;
		node->n = child->n;
		child->n = tmp;
		node = child;
	}
}

/**
 * heap_extract - extracts the root node of a Max Binary Heap
 * @root: double pointer to the root node of the heap
 *
 * Return: value stored in the root node, or 0 on failure
 */
int heap_extract(heap_t **root)
{
	heap_t *last;
	int value;

	if (!root || !*root)
		return (0);

	value = (*root)->n;
	last = get_last_node(*root, tree_size(*root));

	if (last == *root)
	{
		free(last);
		*root = NULL;
		return (value);
	}

	/* detach the last node, then move its value into the root */
	if (last->parent->right == last)
		last->parent->right = NULL;
	else
		last->parent->left = NULL;

	(*root)->n = last->n;
	free(last);

	sift_down(*root);
	return (value);
}

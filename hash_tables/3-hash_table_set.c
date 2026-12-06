#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * find_node - looks for a key in a linked list
 * @head: first node of the list
 * @key: the key to look for
 *
 * Return: the node holding the key, or NULL if not found
 */
static hash_node_t *find_node(hash_node_t *head, const char *key)
{
	while (head != NULL)
	{
		if (strcmp(head->key, key) == 0)
			return (head);
		head = head->next;
	}

	return (NULL);
}

/**
 * new_node - creates a node holding copies of a key and a value
 * @key: the key to duplicate
 * @value: the value to duplicate
 *
 * Return: the new node, or NULL if it failed
 */
static hash_node_t *new_node(const char *key, const char *value)
{
	hash_node_t *node;

	node = malloc(sizeof(hash_node_t));
	if (node == NULL)
		return (NULL);

	node->key = strdup(key);
	node->value = strdup(value);
	if (node->key == NULL || node->value == NULL)
	{
		free(node->key);
		free(node->value);
		free(node);
		return (NULL);
	}

	node->next = NULL;

	return (node);
}

/**
 * hash_table_set - adds or updates an element in a hash table
 * @ht: the hash table
 * @key: the key, cannot be an empty string
 * @value: the value associated with the key, will be duplicated
 *
 * Return: 1 if it succeeded, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	hash_node_t *node;
	char *copy;
	unsigned long int index;

	if (ht == NULL || ht->array == NULL || key == NULL || *key == '\0' ||
	    value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	node = find_node(ht->array[index], key);
	if (node != NULL)
	{
		copy = strdup(value);
		if (copy == NULL)
			return (0);
		free(node->value);
		node->value = copy;
		return (1);
	}

	node = new_node(key, value);
	if (node == NULL)
		return (0);

	node->next = ht->array[index];
	ht->array[index] = node;

	return (1);
}

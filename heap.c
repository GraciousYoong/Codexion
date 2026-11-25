/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gyoong <gyoong@student.42kl.edu.my>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 14:53:59 by gyoong            #+#    #+#             */
/*   Updated: 2026/11/25 14:53:59 by gyoong           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
Decides who goes first: returns true if coder a should be served before b.
- FIFO: smaller request_seq wins (whoever asked first).
- EDF: earlier burnout_deadline wins (closest to burning out).
  If deadlines are equal, falls back to request_seq as the tie-breaker.
This is the only function that knows about the scheduler.
*/
static bool	has_priority(t_coder *a, t_coder *b)
{
	if (a->data->scheduler == EDF
		&& a->burnout_deadline != b->burnout_deadline)
		return (a->burnout_deadline < b->burnout_deadline);
	return (a->request_seq < b->request_seq);
}

/*
Swaps two coder pointers inside the heap array.
Only the pointers move; the coders themselves stay where they are.
*/
static void	swap(t_coder **a, t_coder **b)
{
	t_coder	*temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

/*
Adds a coder to the waiting list ("join the line").
- Places the coder at the end of the array, then bubbles it up:
  while it has priority over its parent ((i - 1) / 2), swap them.
- Returns false if the heap is full (would mean a coder queued twice).
- Caller must hold the dongle's dongle_lock.
In this project: at most 1 compare/swap, since capacity is 2.
*/
bool	heap_push(t_heap *heap, t_coder *coder)
{
	int	i;
	int	parent;

	if (heap->size >= heap->capacity)
		return (false);
	i = heap->size;
	heap->array[i] = coder;
	heap->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!has_priority(heap->array[i], heap->array[parent]))
			break ;
		swap(&heap->array[i], &heap->array[parent]);
		i = parent;
	}
	return (true);
}

/*
Moves the element at index i down until the heap rule holds again.
- Compares it with its children (2i + 1 and 2i + 2), swaps with the
  one that has priority, and repeats until neither child beats it.
- The "< heap->size" checks stop it reading past the end of the tree.
In this project: always returns on the first pass, because at most
one element remains after a pop.
*/
static void	sift_down(t_heap *heap, int i)
{
	int	best;
	int	left;
	int	right;

	while (true)
	{
		best = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < heap->size
			&& has_priority(heap->array[left], heap->array[best]))
			best = left;
		if (right < heap->size
			&& has_priority(heap->array[right], heap->array[best]))
			best = right;
		if (best == i)
			return ;
		swap(&heap->array[i], &heap->array[best]);
		i = best;
	}
}

/*
Removes and returns the coder at the top ("my turn, leave the line").
- Saves array[0], moves the last element to the top, shrinks size,
  then sifts the new top down to its correct place.
- Returns NULL if the heap is empty.
- Caller must hold the dongle's dongle_lock.
*/
t_coder	*heap_pop(t_heap *heap)
{
	t_coder	*top;

	if (heap->size == 0)
		return (NULL);
	top = heap->array[0];
	heap->size--;
	heap->array[0] = heap->array[heap->size];
	sift_down(heap, 0);
	return (top);
}

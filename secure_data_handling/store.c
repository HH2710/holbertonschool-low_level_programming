#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}

int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return 0;

	/* Task 3 : entrees invalides -> on detruit la session */
	if (!st || !s->id) {
		session_destroy(s);
		return 0;
	}

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0) {
			/* Task 3 : doublon -> on detruit la session refusee */
			session_destroy(s);
			return 0;
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n) {
		/* Task 3 : echec du malloc du noeud -> on detruit la session */
		session_destroy(s);
		return 0;
	}

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
		cur = cur->next;
	}
	return NULL;
}

int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;

	/* Task 4 : ne jamais laisser une vieille valeur dans *out */
	if (out)
		*out = NULL;

	if (!st || !id)
		return 0;

	prev = NULL;
	cur = st->head;

	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			/* 1. decrocher le noeud de la liste */
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;

			/* 2. Task 4 : donner OU detruire, jamais les deux */
			if (out)
				*out = cur->sess;
			else
				session_destroy(cur->sess);

			/* 3. liberer le noeud */
			cur->sess = NULL;
			cur->next = NULL;
			free(cur);
			return 1;
		}
		prev = cur;
		cur = cur->next;
	}

	return 0;
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	while (cur) {
		next = cur->next;

		session_destroy(cur->sess);

		free(cur);

		cur = next;
	}
	st->head = NULL;
}

#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;

	/* Task 1 : refuser les entrees invalides */
	if (!id)
		return NULL;
	if (data_len > 0 && !data)
		return NULL;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
		return NULL;

	/* Task 1 : la session fait sa PROPRE copie de l'id */
	s->id = (char *)malloc(strlen(id) + 1);
	if (!s->id) {
		free(s);
		return NULL;
	}
	strcpy(s->id, id);

	s->uid = uid;

	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			/* Task 1 : defaire ce qui a reussi avant */
			free(s->id);
			free(s);
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	} else {
		s->data = NULL;
		s->data_len = 0;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	/* Task 2 : "clear" : on libere et on remet a zero */
	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	if (!data)
		return 0;

	/* Task 2 : realloc dans tmp, on ne touche s->data qu'en cas de succes */
	tmp = (unsigned char *)realloc(s->data, data_len);
	if (!tmp)
		return 0;

	s->data = tmp;
	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	/* Task 1 : id est maintenant possede par la session, on peut le liberer */
	free(s->id);
	free(s->data);
	free(s);
}

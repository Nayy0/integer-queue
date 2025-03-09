#ifndef IFIFO_H
#define IFIFO_H

typedef void (func_t)(int);

/* file d'entiers */
struct ififo_node_s;
struct ififo_s;

/* Les fonctions renvoyant un entier pour indiquer la bonne terminaison (ou pas)
   renvoient 0 en cas de bon comportement, et -1 sinon */

/* alloue et initialise une file ; retourne NULL en cas d'erreur */
extern struct ififo_s *ififo_new();
/* la file est elle vide ? */
extern int ififo_is_empty(struct ififo_s *f);
/* ajout d'un entier en fin de file */
extern int ififo_enqueue(struct ififo_s *, int);
/* enleve l'element en tete de file ; entier stocke a l'adresse res (si res != NULL) */
extern int ififo_dequeue(struct ififo_s *, int * res);
/* renvoie la valeur de l'element de tete, sans modifier la file. */
extern int ififo_head(const struct ififo_s *);
/* applique la fonction fn sur la valeur int de chaque nœud, dans l'ordre, du
   premier au dernier element de la file. */
extern int ififo_apply(struct ififo_s *f, func_t *fn);
/* libere la memoire associee a la file */
extern int ififo_del(struct ififo_s *f);


#endif

/* ajouter les librairies necessaires */
#include <stdlib.h>
#include "ififo.h" /* pour funct_t */

struct ififo_node_s{
  int value;
  struct ififo_node_s *next;
};

struct ififo_s{
  struct ififo_node_s* first;
  struct ififo_node_s* last;
};

struct ififo_s* ififo_new(){
  struct ififo_s* res=malloc(sizeof(struct ififo_s));
  return res;
}

int ififo_is_empty(struct ififo_s *f){
  return f->first==NULL;
}

int ififo_enqueue(struct ififo_s *f, int val){
  struct ififo_node_s* node=malloc(sizeof(struct ififo_node_s));
  node->value=val;
  if(f->last!=NULL)
    f->last->next=node;
  else{
    f->first=node;
  }
  f->last=node;
  return 1;
}

int ififo_dequeue(struct ififo_s *f, int * res){
  if(f->first==NULL)
    return 0;
  if(res!=NULL){
  *res=f->first->value;
  }
  struct ififo_s *node_to_free=f->first;
  if(f->first==f->last){
    f->first=NULL;
    f->last=NULL;
  }else{
    f->first=f->first->next;
  }
  free(node_to_free);
  return 1;
}

int ififo_head(const struct ififo_s *f){
  if(f->first==NULL)
    return NULL;
  return f->first->value;
  
}

int ififo_del(struct ififo_s *f){
  int *val;
  if (f->first!=NULL){
    while(f->first!=NULL)
      ififo_dequeue(f,val);
  }
  free(f);
  return 1;
}

int ififo_apply(struct ififo_s *f, func_t *fn){
  if(f->first==NULL)
    return 0;
  *(fn)(f->fist->value);
  struct ififo_node_s current_node=f->first;
  while(current_node->next!=NULL){
    *(fn)(current_node->value);
    current_node=current_node->next;
  }
}

/* coder les differentes fonctions de ififo.h */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"
#include "lexer/lexer.h"
#include "tree/tree.h"

int minishell_rm(Shell *shell, int argc, char **argv) {
  if (shell->debug_mode) {
    printf("[TRACE] Début fonction minishell_rm\n");
  }

  int recursive = 0;
  char *path = NULL;

  int i;
  for (i = 0; i < argc; i++) {
    if (!strcmp(argv[i], "-r")) {
      recursive = 1;
    } else {
      path = argv[i];
    }
  }

  if (!path) {
    printf("rm : Veuillez spécifier un élément\n");
    return EXIT_FAILURE;
  }

  int found;

  branch *b;
  branch *current_branch = (path[0] == '/') ? shell->root : shell->cwd;

  Node *first_word = lexer(path, "/");
  Node *current_word, *to_remove;
  branch *target = NULL, *prev = NULL;

  if (!first_word) {
    branch *new_b;

    branch_free(shell->root);
    shell->root = NULL;
    shell->cwd = NULL;

    if ((new_b = branch_create("root", Folder)) == NULL) {
      printf("rm: erreur allocation new_b\n");
      return EXIT_FAILURE;
    }

    shell->root = new_b;
    shell->cwd = new_b;

    printf("Suppression de la racine, nouvelle arborescence chargée.\n");
    return EXIT_SUCCESS;
  }

  for (current_word = first_word; current_word->next != NULL;
       current_word = current_word->next) {
    found = 0;

    for (b = current_branch->first_child; b; b = b->next_sibling) {
      if (!strcmp(b->nom, current_word->data)) {
        current_branch = b;
        found = 1;
      }
    }

    if (!found) {
      printf("rm : \"%s\" est introuvable\n", current_word->data);
      lexer_free(&first_word);
      return EXIT_FAILURE;
    }
  }
  to_remove = current_word;

  if (!strcmp(current_branch->first_child->nom, to_remove->data)) {
    if (current_branch->first_child->type == Folder && !recursive) {
      printf("rm : rm -r est nécessaire pour un dossier\n");
      lexer_free(&first_word);
      return EXIT_FAILURE;
    }

    branch *temp;

    temp = current_branch->first_child->next_sibling;

    branch_free(current_branch->first_child);
    current_branch->first_child = temp;

    lexer_free(&first_word);
    return EXIT_SUCCESS;
  }

  for (b = current_branch->first_child; b; b = b->next_sibling) {
    if (!strcmp(b->nom, to_remove->data)) {
      target = b;
      break;
    }

    prev = b;
  }

  if (!target) {
    printf("rm : \"%s\" est introuvable\n", to_remove->data);
    lexer_free(&first_word);
    return EXIT_FAILURE;
  }
  if (target->type == Folder && !recursive) {
    printf("rm : rm -r est nécessaire pour un dossier\n");
    lexer_free(&first_word);
    return EXIT_FAILURE;
  }

  branch *temp;

  temp = target->next_sibling;
  branch_free(target);

  prev->next_sibling = temp;

  lexer_free(&first_word);
  return EXIT_SUCCESS;
}

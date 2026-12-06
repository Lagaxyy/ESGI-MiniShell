#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"
#include "tree/tree.h"
#include "lexer/lexer.h"

int minishell_rm(Shell *shell, int argc, char **argv)
{
  if (shell->debug_mode)
  {
    printf("[TRACE] Début fonction minishell_rm\n");
  }

  int recursive = 0;
  char *path = NULL;

  int i;
  for (i = 0; i < argc; i++)
  {
    if (!strcmp(argv[i], "-r"))
    {
      recursive = 1;
    }
    else
    {
      path = argv[i];
    }
  }

  if (!path)
  {
    printf("rm : Veuillez spécifier un élément\n");
    return EXIT_FAILURE;
  }

  branch *current_branch = (path[0] == '/') ? shell->root : shell->cwd;

  Node *first_word = lexer(path, "/");
  Node *current_word;
  branch *target = NULL;

  for (current_word = first_word; current_word != NULL; current_word = current_word->next)
  {
    target = branch_find_child(current_branch, current_word->data);

    if (!target)
    {
      printf("rm : \"%s\" est introuvable\n", current_word->data);
      lexer_free(&first_word);
      return EXIT_FAILURE;
    }

    if (current_word->next != NULL)
      current_branch = target;
  }

  if (!target)
  {
    printf("rm : impossible de supprimer l'élément\n");
    lexer_free(&first_word);
    return EXIT_FAILURE;
  }

  if (target->type == Folder && !recursive)
  {
    printf("rm : rm -r est nécessaire pour un dossier\n");
    lexer_free(&first_word);
    return EXIT_FAILURE;
  }

  printf("rm : \"%s\" supprimé\n", target->nom);
  branch_free(target);
  return EXIT_SUCCESS;

/*   TODO : Supprimer la branch de la liste chainée
 */
}
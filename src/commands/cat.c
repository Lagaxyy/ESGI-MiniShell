#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"
#include "lexer/lexer.h"
#include "tree/tree.h"

int minishell_cat(Shell *shell, int argc, char **argv) {
  branch *current;
  branch *target;
  Node *first_word;
  Node *current_word;

  if (shell->debug_mode)
    printf("[TRACE] Début fonction minishell_cat\n");

  
  if (argc == 0) {
    printf("cat : one argument expected\n");
    return EXIT_FAILURE;
  }
  if (argc > 1) {
    printf("cat : only one argument expected\n");
    return EXIT_FAILURE;
  }

  
  if (argv[0][0] == '/')
    current = shell->root;
  else
    current = shell->cwd;

  first_word = lexer(argv[0], "/");
  if (first_word == NULL) {
    
    printf("cat : \"%s\" is a directory\n", argv[0]);
    return EXIT_FAILURE;
  }


  for (current_word = first_word; current_word != NULL;
       current_word = current_word->next) {
    if (!strcmp(current_word->data, ".")) {
      /* toujours aussi peu sexy */
    } else if (!strcmp(current_word->data, "..")) {
      if (current->parent)
        current = current->parent;
    } else {
      target = branch_find_child(current, current_word->data);

      if (!target) {
        printf("cat : \"%s\" not found\n", current_word->data);
        lexer_free(&first_word);
        return EXIT_FAILURE;
      }

     
      if (current_word->next != NULL && target->type != Folder) {
        printf("cat : \"%s\" is not a directory\n", current_word->data);
        lexer_free(&first_word);
        return EXIT_FAILURE;
      }

      current = target;
    }
  }

  lexer_free(&first_word);

  
  if (current->type == Folder) {
    printf("cat : \"%s\" is a directory\n", argv[0]);
    return EXIT_FAILURE;
  }

  

  if (shell->debug_mode)
    printf("[TRACE] Fin fonction minishell_cat\n");
  return EXIT_SUCCESS;
}
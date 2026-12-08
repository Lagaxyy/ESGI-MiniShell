#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"
#include "lexer/lexer.h"
#include "tree/tree.h"

int minishell_mkdir(Shell *shell, int argc, char **argv)
{
    branch *parent;
    branch *target;
    branch *new_dir;
    Node *first_word;
    Node *current_word;

    if (shell->debug_mode)
        printf("[TRACE] Début fonction minishell_mkdir\n");

    if (argc == 0)
    {
        printf("mkdir : one argument expected\n");
        return EXIT_FAILURE;
    }
    if (argc > 1)
    {
        printf("mkdir : only one argument expected\n");
        return EXIT_FAILURE;
    }

    if (argv[0][0] == '/')
        parent = shell->root;
    else
        parent = shell->cwd;

    first_word = lexer(argv[0], "/");
    if (first_word == NULL)
    {
        printf("mkdir : missing name for the new directory\n");
        return EXIT_FAILURE;
    }

    for (current_word = first_word; current_word->next != NULL;
         current_word = current_word->next)
    {
        if (!strcmp(current_word->data, "."))
        {
            /* Bon pas pareil que pour cd, on va laisser vide même
            si c'est pas sexy*/
        }
        else if (!strcmp(current_word->data, ".."))
        {
            if (parent->parent)
                parent = parent->parent;
        }
        else
        {
            target = branch_find_child(parent, current_word->data);

            if (!target)
            {
                printf("mkdir : \"%s\" not found\n", current_word->data);
                lexer_free(&first_word);
                return EXIT_FAILURE;
            }

            if (target->type != Folder)
            {
                printf("mkdir : \"%s\" is not a directory\n", current_word->data);
                lexer_free(&first_word);
                return EXIT_FAILURE;
            }

            parent = target;
        }
    }

    if (!strcmp(current_word->data, ".") || !strcmp(current_word->data, ".."))
    {
        printf("mkdir : \"%s\" is not an allowed name for a directory\n", current_word->data);
        lexer_free(&first_word);
        return EXIT_FAILURE;
    }

    new_dir = branch_create(current_word->data, Folder);
    if (!new_dir)
    {
        printf("mkdir : cannot create \"%s\" \n",
               current_word->data);
        lexer_free(&first_word);
        return EXIT_FAILURE;
    }

    if (!branch_add_child(parent, new_dir))
    {
        printf("mkdir : \"%s\" already exists\n", current_word->data);
        branch_free(new_dir);
        lexer_free(&first_word);
        return EXIT_FAILURE;
    }

    lexer_free(&first_word);

    if (shell->debug_mode)
        printf("[TRACE] Fin fonction minishell_mkdir\n");
    return EXIT_SUCCESS;
}
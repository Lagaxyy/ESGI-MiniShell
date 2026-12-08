#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "commands.h"

static const Command commands[] = {
    {"pwd", "Affiche le chemin absolu du répertoire courant", minishell_pwd,
     "pwd", NULL},
    {"help", "Montre la liste des commandes", command_help, "help", NULL},
    {"ls", "Affiche le contenu d'un répertoire", minishell_ls, "ls",
     "-l : Informations plus précises"},
    {"cd", "Change le repertoire courant", minishell_cd, "cd [chemin]", NULL},
    {"mkdir", "Crée un dossier", minishell_mkdir, "mkdir [chemin]", NULL},
    {"rm", "Supprime un fichier ou un répertoire", minishell_rm, "rm <nom_du_fichier/dossier>", NULL},
    {"touch", "Créer un fichier", minishell_touch, "touch <nom_du_fichier>",
     NULL},
    {"submit",
     "Commande spéciale: soumet une réponse et l'arborescence pour validation "
     "de la mission",
     minishell_submit, "submit [réponse]", NULL},
    {"mission",
     "Commande spéciale: lancer/quitter une mission, reset l'arborescence",
     minishell_mission, "mission [mode]", "start, quit"},
    {NULL, NULL, NULL, NULL}};

const Command *command_find(const char *name) {
  size_t i = 0;
  Command command = commands[0];

  while (command.name != NULL) {
    if (!strcmp(command.name, name)) {
      return commands + i;
    }

    command = commands[++i];
  }

  return NULL;
}

int command_help(Shell *shell, int argc, char **argv) {
  size_t i = 0;
  Command command = commands[0];

  printf("Liste des commandes:\n");
  while (command.name != NULL) {
    printf("\t%s: %s\n", command.name, command.description);
    printf("\t=> %s\n", command.usage);
    if (command.args != NULL) {
      printf("\t  => %s\n\n", command.args);
    } else {
      printf("\n");
    }

    command = commands[++i];
  }
  printf(
      "\t[exit|quit|bye]: Ferme le minishell et renvoie le code de statut\n");
  printf("\t => [exit|quit|bye] <statut>\n\n");

  return 0;
}

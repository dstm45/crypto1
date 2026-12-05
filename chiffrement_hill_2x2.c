
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int modulo(int nombre) { return (nombre % 26 + 26) % 26; }

int pgcd(int a, int b) {
  while (b != 0) {
    int reste = a % b;
    a = b;
    b = reste;
  }

  return a;
}

int inverse_modulaire(int nombre) {
  int i;

  nombre = modulo(nombre);

  for (i = 1; i < 26; i++) {
    if (modulo(nombre * i) == 1) {
      return i;
    }
  }

  return -1;
}

/* Lire correctement un nombre entier */
int lire_entier(char message[]) {
  char ligne[100];
  int nombre;
  char reste;

  while (1) {
    printf("%s", message);

    if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
      return 0;
    }

    if (sscanf(ligne, "%d %c", &nombre, &reste) == 1) {
      if (nombre >= -1000000 && nombre <= 1000000) {
        return nombre;
      }
    }

    printf("Entree invalide ! Veuillez saisir un nombre entier.\n");
  }
}

/* Nettoyer le texte et mettre les lettres en majuscules */
void preparer_texte(char texte[]) {
  int i, j = 0;

  for (i = 0; texte[i] != '\0'; i++) {
    if (isalpha((unsigned char)texte[i])) {
      texte[j] = toupper((unsigned char)texte[i]);
      j++;
    }
  }

  texte[j] = '\0';
}

/* Chiffrement de Hill */
void chiffrer(char texte[], int K[2][2]) {
  int i, x, y;
  int longueur = strlen(texte);

  if (longueur % 2 != 0) {
    texte[longueur] = 'X';
    texte[longueur + 1] = '\0';
    longueur++;
  }

  printf("\nTexte chiffre : ");

  for (i = 0; i < longueur; i += 2) {
    x = texte[i] - 'A';
    y = texte[i + 1] - 'A';

    printf("%c", modulo(K[0][0] * x + K[0][1] * y) + 'A');
    printf("%c", modulo(K[1][0] * x + K[1][1] * y) + 'A');
  }

  printf("\n");
}

/* Dechiffrement de Hill */
void dechiffrer(char texte[], int K[2][2]) {
  int determinant, inverse_det;
  int inverse[2][2];
  int i, x, y;
  int longueur = strlen(texte);

  determinant = K[0][0] * K[1][1] - K[0][1] * K[1][0];

  inverse_det = inverse_modulaire(determinant);

  inverse[0][0] = modulo(K[1][1] * inverse_det);
  inverse[0][1] = modulo(-K[0][1] * inverse_det);
  inverse[1][0] = modulo(-K[1][0] * inverse_det);
  inverse[1][1] = modulo(K[0][0] * inverse_det);

  printf("\nTexte dechiffre : ");

  for (i = 0; i < longueur; i += 2) {
    x = texte[i] - 'A';
    y = texte[i + 1] - 'A';

    printf("%c", modulo(inverse[0][0] * x + inverse[0][1] * y) + 'A');
    printf("%c", modulo(inverse[1][0] * x + inverse[1][1] * y) + 'A');
  }

  printf("\n");
}

int main() {
  int K[2][2];
  int determinant;
  int choix;
  char texte[1000];

  printf("====================================\n");
  printf("       CHIFFREMENT DE HILL 2x2\n");
  printf("====================================\n");

  /* Saisie de la matrice */
  do {
    printf("\nEntrez les elements de la matrice :\n");

    K[0][0] = lire_entier("a = ");
    K[0][1] = lire_entier("b = ");
    K[1][0] = lire_entier("c = ");
    K[1][1] = lire_entier("d = ");

    determinant = modulo(K[0][0] * K[1][1] - K[0][1] * K[1][0]);

    if (pgcd(determinant, 26) != 1) {
      printf("\nMatrice invalide !\n");
      printf(
          "Le determinant doit etre premier, impair, et indivisible par 13\n");
      printf("Veuillez entrer une autre matrice.\n");
    }

  } while (pgcd(determinant, 26) != 1);

  printf("\nMatrice choisie :\n");
  printf("| %d  %d |\n", K[0][0], K[0][1]);
  printf("| %d  %d |\n", K[1][0], K[1][1]);

  /* Choix de l'operation */
  printf("\n1. Chiffrement\n");
  printf("2. Dechiffrement\n");

  do {
    choix = lire_entier("\nVotre choix : ");

    if (choix != 1 && choix != 2) {
      printf("Choix invalide ! Choisissez 1 ou 2.\n");
    }

  } while (choix != 1 && choix != 2);

  /* Saisie du texte */
  printf("\nEntrez votre texte : ");

  if (fgets(texte, sizeof(texte), stdin) == NULL) {
    return 1;
  }

  preparer_texte(texte);

  if (strlen(texte) == 0) {
    printf("\nErreur : aucun texte valide saisi.\n");
  } else if (choix == 1) {
    chiffrer(texte, K);
  } else {
    if (strlen(texte) % 2 != 0) {
      printf("\nErreur : le texte doit contenir un nombre pair de lettres.\n");
    } else {
      dechiffrer(texte, K);
    }
  }

  return 0;
}

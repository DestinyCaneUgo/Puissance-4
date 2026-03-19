#include <SFML/Graphics.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define LIGNES 6
#define COLONNES 7
#define TAILLE_CASE 70

int grille[LIGNES][COLONNES] = { 0 };
int joueur = 1;
int gameOver = 0;

// Placer un pion
int jouer(int col) {
    for (int i = LIGNES - 1; i >= 0; i--) {
        if (grille[i][col] == 0) {
            grille[i][col] = joueur;
            return 1;
        }
    }
    return 0;
}

// Vérifier victoire
int verifierVictoire(int joueur) {
    // Horizontal
    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES - 3; j++) {
            if (grille[i][j] == joueur &&
                grille[i][j + 1] == joueur &&
                grille[i][j + 2] == joueur &&
                grille[i][j + 3] == joueur)
                return 1;
        }
    }

    // Vertical
    for (int i = 0; i < LIGNES - 3; i++) {
        for (int j = 0; j < COLONNES; j++) {
            if (grille[i][j] == joueur &&
                grille[i + 1][j] == joueur &&
                grille[i + 2][j] == joueur &&
                grille[i + 3][j] == joueur)
                return 1;
        }
    }

    // Diagonale ↘
    for (int i = 0; i < LIGNES - 3; i++) {
        for (int j = 0; j < COLONNES - 3; j++) {
            if (grille[i][j] == joueur &&
                grille[i + 1][j + 1] == joueur &&
                grille[i + 2][j + 2] == joueur &&
                grille[i + 3][j + 3] == joueur)
                return 1;
        }
    }

    // Diagonale ↗
    for (int i = 3; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES - 3; j++) {
            if (grille[i][j] == joueur &&
                grille[i - 1][j + 1] == joueur &&
                grille[i - 2][j + 2] == joueur &&
                grille[i - 3][j + 3] == joueur)
                return 1;
        }
    }

    return 0;
}

// Dessiner la grille
void dessinerGrille(sfRenderWindow* window) {
    sfCircleShape* pion = sfCircleShape_create();
    sfCircleShape_setRadius(pion, 25.0f);

    for (int i = 0; i < LIGNES; i++) {
        for (int j = 0; j < COLONNES; j++) {

            if (grille[i][j] == 1)
                sfCircleShape_setFillColor(pion, sfRed);
            else if (grille[i][j] == 2)
                sfCircleShape_setFillColor(pion, sfYellow);
            else
                sfCircleShape_setFillColor(pion, sfWhite);

            sfCircleShape_setPosition(pion, (sfVector2f) {
                (float)j* TAILLE_CASE + 10.0f,
                    (float)i* TAILLE_CASE + 10.0f
            });

            sfRenderWindow_drawCircleShape(window, pion, NULL);
        }
    }

    sfCircleShape_destroy(pion);
}

int main(void)
{
    sfVideoMode mode = { 500, 500, 32 };
    sfRenderWindow* window = sfRenderWindow_create(mode, "Puissance 4", sfClose, NULL);
    sfEvent event;

    if (!window)
        return -1;

    srand((unsigned int)time(NULL));

    while (sfRenderWindow_isOpen(window))
    {
        while (sfRenderWindow_pollEvent(window, &event))
        {
            if (event.type == sfEvtClosed)
                sfRenderWindow_close(window);

            if (event.type == sfEvtMouseButtonPressed && !gameOver)
            {
                int x = event.mouseButton.x;
                int col = x / TAILLE_CASE;

                if (col >= 0 && col < COLONNES)
                {
                    if (jouer(col))
                    {
                        if (verifierVictoire(joueur)) {
                            printf("🎉 Joueur %d gagne !\n", joueur);
                            gameOver = 1;
                        }
                        else {
                            joueur = (joueur == 1) ? 2 : 1;
                        }
                    }
                }
            }
        }

        sfRenderWindow_clear(window, sfBlack);
        dessinerGrille(window);
        sfRenderWindow_display(window);
    }

    sfRenderWindow_destroy(window);
    return 0;
}
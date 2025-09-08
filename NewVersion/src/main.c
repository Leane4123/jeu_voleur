#include <stdio.h>
#include <stdbool.h>
#include <glad/glad.h>
#include <SDL3/SDL.h>
#define SDL_MAIN_HANDLED // Permet d'éviter que SDL redéfinisse la fonction main.

#include "engine/global.h"

int main(int argc, char *argv[]) {

    render_init();
    
    // Variable de contrôle pour la boucle principale
    bool should_quit = false;

    // Boucle principale du programme (gestion des événements SDL)
    while(!should_quit) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) { // Récupération des événements SDL
            switch (event.type) {
                case SDL_EVENT_QUIT: // Si l'utilisateur ferme la fenêtre
                    should_quit = true; // On met fin à la boucle
                    break;

                default:
                    break; // Pour les autres événements, on ne fait rien
            }
        }
    }

    render_begin();

    render_quad(
        (vec2){global.render.width * 0.5, global.render.height * 0.5},
        (vec2){50, 50},
        (vec4){1, 1, 1, 1}
    );
    render_end();

    return 0; // Fin du programme
}

#include <glad/glad.h>
#include <SDL3/SDL.h>

#include "../util.h"
#include "../global.h"

#include "render.h"
#include "render_internal.h"

SDL_Window *render_init_window(u32 width, u32 height){
    // Configuration du profil OpenGL à utiliser (profil Core)
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3); // OpenGL version majeure 3
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3); // OpenGL version mineure 3.3

    // Initialisation de SDL (uniquement pour la gestion vidéo)
    if(SDL_Init(SDL_INIT_VIDEO) < 0) {
        ERROR_EXIT("Could not init SDL: %s\n", SDL_GetError()); // Affiche l'erreur en cas d'échec
        exit(1);
    }

    // Création d'une fenêtre SDL avec OpenGL activé
    SDL_Window *window = SDL_CreateWindow(
        "MyGame",
        800, 600,
        SDL_WINDOW_OPENGL // Indique que la fenêtre doit utiliser OpenGL
    );

    // Vérification que la fenêtre a bien été créée
    if(!window) {
        ERROR_EXIT("Failed to init window: %s\n", SDL_GetError()); // Affiche l'erreur si échec
        exit(1);
    }

    // Création du contexte OpenGL lié à la fenêtre SDL
    SDL_GL_CreateContext(window);

    // Chargement des fonctions OpenGL avec GLAD
    if(!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        ERROR_EXIT("Failed to load GL: %s\n", SDL_GetError());
        exit(1);
    }

    // Affichage des informations sur le rendu OpenGL
    puts("OpenGL Loader");
    printf("Vendor: %s\n", glGetString(GL_VENDOR));       // Affiche le fournisseur de la carte graphique
    printf("Renderer: %s\n", glGetString(GL_RENDERER));   // Affiche le nom du GPU utilisé
    printf("Version: %s\n", glGetString(GL_VERSION));     // Affiche la version d'OpenGL utilisée

    return window;
}

void render_init_quad(u32 *vao, u32 *vbo, u32 *ebo){
    f32 vertices[] = {
      // x    y   z  u  v
        0.5, 0.5, 0, 0, 0, 
        0.5,-0.5, 0, 0, 1
       -0.5,-0.5, 0, 1, 1
       -0.5, 0.5, 0, 1, 0
    }

    u32 indices[] = {
        0, 1, 3
        1, 2, 3
    };

    glGenVertexArrays(1, vao);
    glGenBuffers(1, vbo);
    glGenBuffers(1, ebo);

    glBindVertexArray(*vao);

    glBindBuffer(GL_ARRAY_BUFFER, *vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER sizeof(indices), indices, GL_STATIC_DRAW);

    //xyz
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5* sizeof(f32), NULL);
    glEnableVertexAttribArray(0);

    //uv
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5* sizeof(f32), (void*)(3* sizeof(f32)));
    glad_glEnableVertexAttribArray(1);
}
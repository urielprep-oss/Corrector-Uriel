#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "corrector.h"

#define NUMPALABRAS 70000

// Alfabeto español con caracteres especiales
// Esto es importante para que funcione con palabras como 'niño' o 'acción'
const char ALFABETO_ES[] = {
    'a','b','c','d','e','f','g','h','i','j','k','l','m',
    'n','ñ','o','p','q','r','s','t','u','v','w','x','y','z',
    'á','é','í','ó','ú'
};

// Función para limpiar y normalizar palabras
// Convierte a minúsculas y quita espacios
void LimpiaPalabra(char* palabra) {
    int i = 0, j = 0;
    while (palabra[i]) {
        if (palabra[i] != ' ') {
            if (isalpha((unsigned char)palabra[i])) {
                palabra[j++] = tolower((unsigned char)palabra[i]);
            }
        }
        i++;
    }
    palabra[j] = '\0';
}

// Verifica si una palabra es válida para procesar
int EsPalabraValida(const char* palabra) {
    if (palabra[0] == '\0') return 0;

    for (int i = 0; palabra[i]; i++) {
        if (palabra[i] == ' ') {
            return 0;
        }
    }
    return 1;
}

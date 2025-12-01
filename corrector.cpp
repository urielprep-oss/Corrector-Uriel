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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "corrector.h"
#define NUMPALABRAS 70000

#define MAX_SUGERIDAS 2000
#define TAM_ALFABETO (sizeof(ALFABETO_ES)/sizeof(ALFABETO_ES[0]))
const char ALFABETO_ES[] = {
    'a','b','c','d','e','f','g','h','i','j','k','l','m',
    'n','ñ','o','p','q','r','s','t','u','v','w','x','y','z',
    'á','é','í','ó','ú'
};


int BuscarPalabraEnDiccionario(const char* palabra, char szPalabras[][TAMTOKEN], int iNumElementos) {
    int izquierda = 0;
    int derecha = iNumElementos - 1;

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;
        int comparacion = strcmp(szPalabras[medio], palabra);

        if (comparacion == 0) {
            return medio; 
        }
        else if (comparacion < 0) {
            izquierda = medio + 1;
        }
        else {
            derecha = medio - 1;
        }
    }
    return -1; 
}

void LimpiaPalabra(char* palabra) {
    int i = 0, j = 0;
    while (palabra[i]) {
        if (palabra[i] != ' ') {
            if (isalpha((unsigned char)palabra[i])) {
                palabra[j++] = tolower((unsigned char)palabra[i]);
            }
            else {
                palabra[j++] = palabra[i];
            }
        }
        i++;
    }
    palabra[j] = '\0';
}

int EsPalabraValida(const char* palabra) {
    if (palabra[0] == '\0') return 0;

    for (int i = 0; palabra[i]; i++) {
        if (palabra[i] == ' ') {
            return 0;
        }
    }
    return 1;
}

void Diccionario(char* szNombre, char szPalabras[][TAMTOKEN],
    int iEstadisticas[], int& iNumElementos) {

    FILE* archivo;
    errno_t err = fopen_s(&archivo, szNombre, "r");
    if (err != 0 || archivo == NULL) {
        iNumElementos = 0;
        return;
    }

    char palabra[TAMTOKEN];
    char palabraLimpia[TAMTOKEN];
    int contador = 0;

    for (int i = 0; i < NUMPALABRAS; i++) {
        szPalabras[i][0] = '\0';
        iEstadisticas[i] = 0;
    }

    while (fscanf_s(archivo, "%s", palabra, TAMTOKEN) != EOF && contador < NUMPALABRAS) {
        strcpy_s(palabraLimpia, TAMTOKEN, palabra);
        LimpiaPalabra(palabraLimpia);

        if (palabraLimpia[0] == '\0') {
            continue;
        }

        int encontrada = -1;
        for (int i = 0; i < contador; i++) {
            if (strcmp(szPalabras[i], palabraLimpia) == 0) {
                encontrada = i;
                break;
            }
        }

        if (encontrada != -1) {
            iEstadisticas[encontrada]++;
        }
        else {
            strcpy_s(szPalabras[contador], TAMTOKEN, palabraLimpia);
            iEstadisticas[contador] = 1;
            contador++;
        }
    }

    fclose(archivo);

    
    for (int i = 0; i < contador - 1; i++) {
        for (int j = 0; j < contador - i - 1; j++) {
            if (strcmp(szPalabras[j], szPalabras[j + 1]) > 0) {
                char temp[TAMTOKEN];
                strcpy_s(temp, TAMTOKEN, szPalabras[j]);
                strcpy_s(szPalabras[j], TAMTOKEN, szPalabras[j + 1]);
                strcpy_s(szPalabras[j + 1], TAMTOKEN, temp);

                int tempFreq = iEstadisticas[j];
                iEstadisticas[j] = iEstadisticas[j + 1];
                iEstadisticas[j + 1] = tempFreq;
            }
        }
    }

    iNumElementos = contador;
}

void ClonaPalabras(char* szPalabraLeida, char szPalabrasSugeridas[][TAMTOKEN], int& iNumSugeridas) {
    char palabraLimpia[TAMTOKEN];

    strcpy_s(palabraLimpia, TAMTOKEN, szPalabraLeida);
    LimpiaPalabra(palabraLimpia);

    if (palabraLimpia[0] == '\0') {
        iNumSugeridas = 0;
        return;
    }

    int len = strlen(palabraLimpia);
    iNumSugeridas = 0;

    if (len >= TAMTOKEN || len <= 0) {
        iNumSugeridas = 0;
        return;
    }

    
    int tieneLetra = 0;
    for (int i = 0; i < len; i++) {
        if (isalpha((unsigned char)palabraLimpia[i])) {
            tieneLetra = 1;
            break;
        }
    }

    if (!tieneLetra) {
        iNumSugeridas = 0;
        return;
    }

    
    for (int i = 0; i < len - 1 && iNumSugeridas < MAX_SUGERIDAS; i++) {
        if (palabraLimpia[i] != palabraLimpia[i + 1]) {
            char candidata[TAMTOKEN];
            strcpy_s(candidata, TAMTOKEN, palabraLimpia);
            char temp = candidata[i];
            candidata[i] = candidata[i + 1];
            candidata[i + 1] = temp;

            if (EsPalabraValida(candidata)) {
                strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
                iNumSugeridas++;
            }
        }
    }

    
    for (int i = 0; i < len && iNumSugeridas < MAX_SUGERIDAS; i++) {
        char candidata[TAMTOKEN] = "";

        
        if (i > 0) {
            strncpy_s(candidata, TAMTOKEN, palabraLimpia, i);
        }

        
        if (i < len - 1) {
            strcat_s(candidata, TAMTOKEN, palabraLimpia + i + 1);
        }

        
        if (EsPalabraValida(candidata)) {
            strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
            iNumSugeridas++;
        }
    }

    
    for (int i = 0; i < len && iNumSugeridas < MAX_SUGERIDAS; i++) {
        for (int k = 0; k < TAM_ALFABETO && iNumSugeridas < MAX_SUGERIDAS; k++) {
            char candidata[TAMTOKEN];
            strcpy_s(candidata, TAMTOKEN, palabraLimpia);
            candidata[i] = ALFABETO_ES[k];

            if (EsPalabraValida(candidata)) {
                strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
                iNumSugeridas++;
            }
        }
    }

    
    for (int i = 0; i <= len && iNumSugeridas < MAX_SUGERIDAS; i++) {
        for (int k = 0; k < TAM_ALFABETO && iNumSugeridas < MAX_SUGERIDAS; k++) {
            char candidata[TAMTOKEN] = "";

            
            if (i > 0) {
                strncpy_s(candidata, TAMTOKEN, palabraLimpia, i);
            }

            
            size_t currentLen = strlen(candidata);
            if (currentLen < TAMTOKEN - 1) {
                candidata[currentLen] = ALFABETO_ES[k];
                candidata[currentLen + 1] = '\0';
            }

            
            if (i < len) {
                strcat_s(candidata, TAMTOKEN, palabraLimpia + i);
            }

            if (EsPalabraValida(candidata)) {
                strcpy_s(szPalabrasSugeridas[iNumSugeridas], TAMTOKEN, candidata);
                iNumSugeridas++;
            }
        }
    }

    
    if (iNumSugeridas > 1) {
        
        for (int i = 0; i < iNumSugeridas - 1; i++) {
            for (int j = 0; j < iNumSugeridas - i - 1; j++) {
                if (strcmp(szPalabrasSugeridas[j], szPalabrasSugeridas[j + 1]) > 0) {
                    char temp[TAMTOKEN];
                    strcpy_s(temp, TAMTOKEN, szPalabrasSugeridas[j]);
                    strcpy_s(szPalabrasSugeridas[j], TAMTOKEN, szPalabrasSugeridas[j + 1]);
                    strcpy_s(szPalabrasSugeridas[j + 1], TAMTOKEN, temp);
                }
            }
        }

        
        int escritura = 0;
        for (int lectura = 0; lectura < iNumSugeridas; lectura++) {
            if (lectura == 0 || strcmp(szPalabrasSugeridas[lectura], szPalabrasSugeridas[escritura - 1]) != 0) {
                if (escritura != lectura) {
                    strcpy_s(szPalabrasSugeridas[escritura], TAMTOKEN, szPalabrasSugeridas[lectura]);
                }
                escritura++;
            }
        }
        iNumSugeridas = escritura;
    }
}

void ListaCandidatas(char szPalabrasSugeridas[][TAMTOKEN], int iNumSugeridas,
    char szPalabras[][TAMTOKEN], int iEstadisticas[],
    int iNumElementos, char szListaFinal[][TAMTOKEN],
    int iPeso[], int& iNumLista) {

    iNumLista = 0;

    
    for (int i = 0; i < iNumSugeridas; i++) {
        if (!EsPalabraValida(szPalabrasSugeridas[i])) {
            continue;
        }

        int indice = BuscarPalabraEnDiccionario(szPalabrasSugeridas[i], szPalabras, iNumElementos);
        if (indice != -1) {
            strcpy_s(szListaFinal[iNumLista], TAMTOKEN, szPalabrasSugeridas[i]);
            iPeso[iNumLista] = iEstadisticas[indice];
            iNumLista++;
        }
    }

    
    for (int i = 0; i < iNumLista - 1; i++) {
        for (int j = 0; j < iNumLista - i - 1; j++) {
            if (iPeso[j] < iPeso[j + 1]) {
                
                char tempPalabra[TAMTOKEN];
                strcpy_s(tempPalabra, TAMTOKEN, szListaFinal[j]);
                strcpy_s(szListaFinal[j], TAMTOKEN, szListaFinal[j + 1]);
                strcpy_s(szListaFinal[j + 1], TAMTOKEN, tempPalabra);

                
                int tempPeso = iPeso[j];
                iPeso[j] = iPeso[j + 1];
                iPeso[j + 1] = tempPeso;
            }
        }
    }
}// Ya tengo la bÃºsqueda, ahora aÃ±ado mÃ¡s funciones
// Ordeno el diccionario para que la bÃºsqueda binaria funcione
// FunciÃ³n para generar palabras similares

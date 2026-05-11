#include "tdas/extra.h"
#include "tdas/list.h"
#include "tdas/map.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char id[100];
  char title[100];
  char director[200];
  List *genres;
  float rating;
  int year;
} Film;

// Menú principal
void mostrarMenuPrincipal() {
  limpiarPantalla();
  puts("========================================");
  puts("     Base de Datos de Películas");
  puts("========================================");

  puts("1) Cargar Películas");
  puts("2) Buscar por genero");
  puts("3) Buscar por director");
  puts("4) Buscar por decada");
  puts("5) Busqueda avanzada");
  puts("6) Gestionar watchlist");
  puts("7) SALIR");
}

void menuWatchlist(){
  limpiarPantalla();
    puts("========================================");
    puts("     Gestor De WatchList");
    puts("========================================");
    puts("1) Mostrar peliculas");
    puts("2) Agregar por id");
    puts("3) Eliminar por id");
    puts("4) SALIR");
}

void mostrarPelis(Film *peli){
  printf("ID       : %s\n", peli -> id);
  printf("TITULO   : %s\n", peli -> title);
  printf("DIRECTOR : %s\n", peli -> director);
  printf("AÑO      : %d\n", peli -> year);
  printf("RATING   : %f\n", peli -> rating);
  printf("GENEROS  : ");
  char *aux = list_first(peli -> genres);
  while (aux != NULL){
    printf("%s", aux);
    aux = list_next(peli -> genres);
    if (aux != NULL) printf(", ");
  }
  printf("\n\n");
}

/**
 * Compara dos claves de tipo string para determinar si son iguales.
 * Esta función se utiliza para inicializar mapas con claves de tipo string.
 *
 * @param key1 Primer puntero a la clave string.
 * @param key2 Segundo puntero a la clave string.
 * @return Retorna 1 si las claves son iguales, 0 de lo contrario.
 */
int is_equal_str(void *key1, void *key2) {
  return strcmp((char *)key1, (char *)key2) == 0;
}

/**
 * Compara dos claves de tipo entero para determinar si son iguales.
 * Esta función se utiliza para inicializar mapas con claves de tipo entero.
 *
 * @param key1 Primer puntero a la clave entera.
 * @param key2 Segundo puntero a la clave entera.
 * @return Retorna 1 si las claves son iguales, 0 de lo contrario.
 */
int is_equal_int(void *key1, void *key2) {
  return *(int *)key1 == *(int *)key2; // Compara valores enteros directamente
}

/**
 * Carga películas desde un archivo CSV y las almacena en un mapa por ID.
 */
void cargar_peliculas(Map *pelis_byid, Map *pelis_bygenres, Map *porDirector, Map *porDecada) {
  // Intenta abrir el archivo CSV que contiene datos de películas
  FILE *archivo = fopen("data/Top1500.csv", "r");
  if (archivo == NULL) {
    perror("Error al abrir el archivo"); // Informa si el archivo no puede abrirse
    return;
  }

  char **campos;
  // Leer y parsear una línea del archivo CSV. La función devuelve un array de
  // strings, donde cada elemento representa un campo de la línea CSV procesada.
  campos = leer_linea_csv(archivo, ','); // Lee los encabezados del CSV

  // Lee cada línea del archivo CSV hasta el final
  while ((campos = leer_linea_csv(archivo, ',')) != NULL) {
    // Crea una nueva estructura Film y almacena los datos de cada película
    Film *peli = (Film *)malloc(sizeof(Film));
    strcpy(peli->id, campos[1]);        // Asigna ID
    strcpy(peli->title, campos[5]);     // Asigna título
    strcpy(peli -> director, campos[14]);
    peli->genres = split_string(campos[11], ",");       // Inicializa la lista de géneros
    peli->year = atoi(campos[10]); // Asigna año, convirtiendo de cadena a entero
    peli -> rating = atof(campos[8]); //de cadena a float

    
    // Inserta la película en el mapa usando el ID como clave
    map_insert(pelis_byid, peli->id, peli);
  
    // Obtiene el primer género de la lista de géneros de la película
    char *genre = list_first(peli->genres);
    // Itera sobre cada género de la película
    while (genre != NULL) {
        // Busca el género en el mapa pelis_bygenres
        MapPair *genre_pair = map_search(pelis_bygenres, genre);

        // Si el género no existe en el mapa, crea una nueva lista y agrégala al mapa
        if (genre_pair == NULL) {
            List *new_list = list_create();
            list_pushBack(new_list, peli);
            map_insert(pelis_bygenres, genre, new_list);
        } else {
            // Si el género ya existe en el mapa, obtén la lista y agrega la película
            List *genre_list = (List *)genre_pair->value;
            list_pushBack(genre_list, peli);
        }

        // Avanza al siguiente género en la lista
        genre = list_next(peli->genres);
    }

    // mapa por director.
    MapPair *resultado = map_search(porDirector, peli -> director);
    if (resultado == NULL){ //director no existe en el mapa
      List *listaPelisDirector = list_create();
      list_pushBack(listaPelisDirector, peli);
      map_insert(porDirector, peli -> director, listaPelisDirector);
    } else { // si existe el director, la peli la agregamos a su lista.
      list_pushBack(resultado -> value, peli);
    }

    //mapa por decada
    int *decada = malloc(sizeof(int));
    *decada = (peli -> year / 10) * 10;

    MapPair *resultadoDecada = map_search(porDecada, decada); 
    if (resultadoDecada == NULL){ //no existe la decada
      List *listaDecadas = list_create();
      list_pushBack(listaDecadas, peli);
      map_insert(porDecada, decada, listaDecadas);
    } else { //la decada ya existe
      free(decada);
      list_pushBack(resultadoDecada -> value, peli);
    }
  }
  fclose(archivo); // Cierra el archivo después de leer todas las líneas
printf("\nPeliculas cargadas exitosamente.\n\n");
  /*
  // Itera sobre el mapa para mostrar las películas cargadas
  MapPair *pair = map_first(pelis_byid);
  while (pair != NULL) {
    Film *peli = pair->value;
    printf("ID: %s, Título: %s, Año: %d\n", peli->id, peli->title, peli->year);
    

    printf("Géneros: ");
    for(char *genre = list_first(peli->genres); genre != NULL; genre = list_next(peli->genres))
      printf("%s, ", genre);
    printf("\n");
    
    pair = map_next(pelis_byid); // Avanza al siguiente par en el mapa
  }*/
}

/*
void buscar_por_id(Map *pelis_byid) {
  char id[10]; // Buffer para almacenar el ID de la película

  printf("Ingrese el id de la película: ");
  scanf("%s", id); // Lee el ID del teclado

  // Busca el par clave-valor en el mapa usando el ID proporcionado
  MapPair *pair = map_search(pelis_byid, id);

  // Si se encontró el par clave-valor, se extrae y muestra la información de la
  // película
  if (pair != NULL) {
    Film *peli =
        pair->value; // Obtiene el puntero a la estructura de la película
    // Muestra el título y el año de la película
    printf("Título: %s, Año: %d\n", peli->title, peli->year);
  } else {
    // Si no se encuentra la película, informa al usuario
    printf("La película con id %s no existe\n", id);
  }
}*/
void buscar_por_genero(Map *porGenero){
  char genero[100];
  
  printf("Ingresa el genero a buscar: ");
  scanf(" %99[^\n]", genero);

  MapPair *buscarGenero = map_search(porGenero, genero);
  if (buscarGenero == NULL){
    printf("No se encontraron peliculas de ese genero.\n");
    return;
  }
  // si se encontraron peliculas
  List *lista = buscarGenero -> value;
  Film *peli = list_first(lista);
  while (peli != NULL){
    mostrarPelis(peli);
    peli = list_next(lista);
  }
}

void buscar_por_director(Map *porDirector){
  char director[200];
  
  printf("Ingresa el nombre del director a buscar: ");
  scanf(" %199[^\n]", director);

  MapPair *buscarDirector = map_search(porDirector, director);
  if (buscarDirector == NULL){
    printf("No se encontraron peliculas de ese director\n");
    return;
  }
  //si se encontraron pelis.
  List *lista = buscarDirector -> value;
  Film *peli = list_first(lista);
  while (peli != NULL){
    mostrarPelis(peli);
    peli = list_next(lista);
  }
}

void buscar_por_decada(Map *porDecada){
  int decada;
  
  printf("Ingresa la decada a filtar: ");
  scanf("%i", &decada);  

  int anno = (decada / 10) * 10;
  MapPair *buscarDecada = map_search(porDecada, &anno);
  if (buscarDecada == NULL){
    printf("No se encontraron peliculas de aquella decada\n");
    return;
  }
  //si se encontraron
  List *lista = buscarDecada -> value;
  Film *peli = list_first(lista);
  while (peli != NULL){
    mostrarPelis(peli);
    peli = list_next(lista);
  }
}

void busqueda_avanzada(Map *porGenero){
  int decada;
  char genero[100];

  printf("Ingresa el genero a buscar: ");
  scanf(" %99[^\n]", genero);
  
  printf("Ingresa la decada a filtar: ");
  scanf("%i", &decada); 

  int anno = (decada / 10) * 10;

  MapPair *buscarGenero = map_search(porGenero, genero);
  if (buscarGenero == NULL){
    printf("No se encontraron peliculas de aquella decada\n");
    return;
  }

  List *lista = buscarGenero -> value;
  Film *peli = list_first(lista);
  int contador = 0; //pelis encontradas.
  while (peli != NULL){
    if ((peli -> year / 10) * 10 == anno){
      if (contador == 0)printf("pelicula/as encontradas:\n");
      mostrarPelis(peli);
      contador++;
    }
    peli = list_next(lista);
  }
  if (contador == 0) printf("No se encontraron peliculas que cumplan con lo solicidato\n");
}

void gestionar_watchlist(List *watchList, Map *porId){
  char opcion;
  char id[100];

  do {
    menuWatchlist();
    printf("Ingrese su opcion: ");
    scanf(" %c", &opcion);

    switch (opcion){
      case '1':{ //mostrar pelis
        if (list_size(watchList) == 0){
          printf("Watchlist vacio\n");
        } else {
          Film *peli = list_first(watchList);
          while (peli != NULL){
            mostrarPelis(peli);
            peli = list_next(watchList);
          }
        }
        break;
      }
      
      case '2':{ //agregar pelis
        printf("Ingrese el id de la pelicula para agregar: ");
        scanf(" %99s", id);
        MapPair *buscarId = map_search(porId, id);
        if (buscarId == NULL){
          printf("No se encontro esa pelicula en la watchList\n");
          break;
        }
        Film *peli = list_first(watchList);
        while (peli != NULL){ //ver si ya existe esta peli en el watchlist
          if (strcmp(peli -> id, id) == 0){
            printf("La pelicula ya esta en Watchlist\n");
            break;
          }
          peli = list_next(watchList);
        }
        if (peli == NULL){
          list_pushBack(watchList, buscarId -> value);
          printf("La pelicula se agrego a la watchList exitosamente\n");
        }
        break;
      }
      
      case '3':{
        printf("Ingrese el id de la pelicula para eliminar: ");
        scanf(" %99s", id);
        Film *peli = list_first(watchList);
        while (peli != NULL){
          if (strcmp(peli -> id, id) == 0){
            list_popCurrent(watchList);
            printf("La pelicula se elimino de la watchList exitosamente\n");
            break;
          }
          peli = list_next(watchList);
        }
        if (peli == NULL) printf("No se encontro esa pelicula en la watchList\n");
        break;
      }

      case '4':
        break;

      default:
        printf("Opcion no valida\n");
    }
    presioneTeclaParaContinuar();
  } while (opcion != '4');
}

int main() {
  char opcion; // Variable para almacenar una opción ingresada por el usuario
               // (sin uso en este fragmento)

  // Crea un mapa para almacenar películas, utilizando una función de
  // comparación que trabaja con claves de tipo string.
  Map *porId = map_create(is_equal_str);
  Map *porGenero = map_create(is_equal_str);
  Map *porDirector = map_create(is_equal_str);
  Map *porDecada = map_create(is_equal_int);
  List *watchList = list_create();

  // Recuerda usar un mapa por criterio de búsqueda

  do {
    mostrarMenuPrincipal();
    printf("Ingrese su opción: ");
    scanf(" %c", &opcion);

    switch (opcion) {
    case '1':
      cargar_peliculas(porId, porGenero, porDirector, porDecada);
      break;
    case '2':
      //buscar_por_id(pelis_byid);
      buscar_por_genero(porGenero);
      break;
    case '3':
      buscar_por_director(porDirector);
      break;
    case '4':
      buscar_por_decada(porDecada);
      break;
    case '5':
      busqueda_avanzada(porGenero);
      break;
    case '6':
      gestionar_watchlist(watchList, porId);
      break;
    case '7':
      printf("\nAdios!!!!!!!!!\n\n");
      break;
    default:
      printf("Opcion no valida\n");
    }
    presioneTeclaParaContinuar();
  } while (opcion != '7');
  

  return 0;
}

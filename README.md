### Para poder compilar la tarea 2 se debe digitar el siguiente comando en la shell:
gcc tarea2.c tdas/extra.c tdas/list.c tdas/map.c -o tarea2

### Para poder ejecutar la tarea 2 se debe digitar el siguiente comando en la shell:
./tarea2



# EJEMPLO DE COMO SE USA:

Al ejecutar ./tarea2 aparece el menú principal:

========================================
     Base de Datos de Películas
========================================
1) Cargar Películas
2) Buscar por Género
3) Buscar por Director
4) Buscar por Década
5) Búsqueda Avanzada (Género + Década)
6) Gestionar Mi Watchlist
7) Salir
========================================
Ingrese su opción: 1

Películas cargadas con éxito.

Buscar por género (opción 2):

Ingrese el género: Drama

ID: tt0111161
Título: The Shawshank Redemption
Director: Frank Darabont
Año: 1994
Rating: 9.3
Géneros: Drama
----------------------------------------
ID: tt0068646
Título: The Godfather
Director: Francis Ford Coppola
Año: 1972
Rating: 9.2
Géneros: Crime, Drama
----------------------------------------

Buscar por década (opción 4):

Ingrese el año de la década (ej. 1990): 1990

Películas de 1990 a 1999:
ID: tt0110912
Título: Pulp Fiction
Director: Quentin Tarantino
Año: 1994
Rating: 8.9
...

Agregar a Watchlist (opción 6):

--- Mi Watchlist ---
1) Ver Watchlist
2) Agregar película
3) Eliminar película
4) Volver
Ingrese su opcion: 2
Ingrese el id de la pelicula para agregar: tt0111161
La pelicula se agrego a la watchList exitosamente

Ver Watchlist (opción 1 del submenú):

ID: tt0111161
Título: The Shawshank Redemption
Director: Frank Darabont
Año: 1994
Rating: 9.3
Géneros: Drama
----------------------------------------
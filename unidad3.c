#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TAM_ISBN 20
#define TAM_TITULO 100
#define TAM_AUTOR 60
#define TAM_CATEGORIA 40
#define TAM_LINEA 256
typedef struct {
    int codigo;
    char isbn[TAM_ISBN];
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    char categoria[TAM_CATEGORIA];
    int anio;
    int ejemplares;
} Libro;
typedef struct Nodo {
    Libro libro;
    struct Nodo *izq;
    struct Nodo *der;
} Nodo;
static void quitarSalto(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}
static int leerEntero(const char *msg, int min, int max) {
    char linea[TAM_LINEA], *fin;
    long v;
    while (1) {
        printf("%s", msg);
        if (!fgets(linea, sizeof linea, stdin)) exit(0);
        v = strtol(linea, &fin, 10);
        if (fin == linea || (*fin != '\n' && *fin != '\0'))
            printf("  Entrada invalida: ingrese un numero entero.\n");
        else if (v < min || v > max)
            printf("  Valor fuera de rango (%d a %d).\n", min, max);
        else
            return (int)v;
    }
}
static void leerTexto(const char *msg, char *dest, size_t tam) {
    char linea[TAM_LINEA];
    while (1) {
        printf("%s", msg);
        if (!fgets(linea, sizeof linea, stdin)) exit(0);
        quitarSalto(linea);
        if (strlen(linea) == 0)
            printf("  El campo no puede estar vacio.\n");
        else if (strlen(linea) >= tam)
            printf("  Texto demasiado largo (maximo %zu caracteres).\n", tam - 1);
        else {
            strcpy(dest, linea);
            return;
        }
    }
}
static int isbnValido(const char *s) {
    int digitos = 0;
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) digitos++;
        else if (*s != '-') return 0;
    }
    return digitos == 10 || digitos == 13;
}
static void leerIsbn(const char *msg, char *dest) {
    char tmp[TAM_ISBN];
    while (1) {
        leerTexto(msg, tmp, TAM_ISBN);
        if (isbnValido(tmp)) { strcpy(dest, tmp); return; }
        printf("  ISBN invalido: use 10 o 13 digitos (se permiten guiones).\n");
    }
}
static void mostrarLibro(const Libro *l) {
    printf("  Codigo     : %d\n", l->codigo);
    printf("  ISBN       : %s\n", l->isbn);
    printf("  Titulo     : %s\n", l->titulo);
    printf("  Autor      : %s\n", l->autor);
    printf("  Categoria  : %s\n", l->categoria);
    printf("  Anio       : %d\n", l->anio);
    printf("  Ejemplares : %d\n", l->ejemplares);
    printf("  ------------------------------------\n");
}
static Nodo *crearNodo(Libro l) {
    Nodo *n = (Nodo *)malloc(sizeof(Nodo));
    if (!n) { printf("Error: sin memoria.\n"); exit(1); }
    n->libro = l;
    n->izq = n->der = NULL;
    return n;
}
Nodo *insertar(Nodo *raiz, Libro l, int *ok) {
    if (raiz == NULL) { *ok = 1; return crearNodo(l); }
    if (l.codigo < raiz->libro.codigo)
        raiz->izq = insertar(raiz->izq, l, ok);
    else if (l.codigo > raiz->libro.codigo)
        raiz->der = insertar(raiz->der, l, ok);
    else
        *ok = 0;
    return raiz;
}
Nodo *buscar(Nodo *raiz, int codigo) {
    if (raiz == NULL || raiz->libro.codigo == codigo) return raiz;
    return codigo < raiz->libro.codigo ? buscar(raiz->izq, codigo)
                                       : buscar(raiz->der, codigo);
}
Nodo *minimo(Nodo *raiz) {
    while (raiz && raiz->izq) raiz = raiz->izq;
    return raiz;
}
Nodo *maximo(Nodo *raiz) {
    while (raiz && raiz->der) raiz = raiz->der;
    return raiz;
}
Nodo *eliminar(Nodo *raiz, int codigo) {
    if (raiz == NULL) return NULL;
    if (codigo < raiz->libro.codigo)
        raiz->izq = eliminar(raiz->izq, codigo);
    else if (codigo > raiz->libro.codigo)
        raiz->der = eliminar(raiz->der, codigo);
    else {
        if (raiz->izq == NULL && raiz->der == NULL) {
            free(raiz);
            return NULL;
        }
        if (raiz->izq == NULL) {
            Nodo *h = raiz->der;
            free(raiz);
            return h;
        }
        if (raiz->der == NULL) {
            Nodo *h = raiz->izq;
            free(raiz);
            return h;
        }
        Nodo *suc = minimo(raiz->der);
        raiz->libro = suc->libro;
        raiz->der = eliminar(raiz->der, suc->libro.codigo);
    }
    return raiz;
}
int contar(Nodo *raiz) {
    if (raiz == NULL) return 0;
    return 1 + contar(raiz->izq) + contar(raiz->der);
}
void inordenLibros(Nodo *raiz) {
    if (!raiz) return;
    inordenLibros(raiz->izq);
    mostrarLibro(&raiz->libro);
    inordenLibros(raiz->der);
}
void preorden(Nodo *raiz) {
    if (!raiz) return;
    printf("%d ", raiz->libro.codigo);
    preorden(raiz->izq);
    preorden(raiz->der);
}
void inorden(Nodo *raiz) {
    if (!raiz) return;
    inorden(raiz->izq);
    printf("%d ", raiz->libro.codigo);
    inorden(raiz->der);
}
void postorden(Nodo *raiz) {
    if (!raiz) return;
    postorden(raiz->izq);
    postorden(raiz->der);
    printf("%d ", raiz->libro.codigo);
}
void dibujarArbol(Nodo *raiz, int nivel) {
    if (!raiz) return;
    dibujarArbol(raiz->der, nivel + 1);
    for (int i = 0; i < nivel; i++) printf("      ");
    printf("[%d]\n", raiz->libro.codigo);
    dibujarArbol(raiz->izq, nivel + 1);
}
void liberarArbol(Nodo *raiz) {
    if (!raiz) return;
    liberarArbol(raiz->izq);
    liberarArbol(raiz->der);
    free(raiz);
}
Nodo *opRegistrar(Nodo *raiz) {
    Libro l;
    int ok = 0;
    printf("\n--- REGISTRAR LIBRO ---\n");
    l.codigo = leerEntero("Codigo (numero entero positivo): ", 1, 999999);
    if (buscar(raiz, l.codigo)) {
        printf("Error: ya existe un libro con el codigo %d.\n", l.codigo);
        return raiz;
    }
    leerIsbn("ISBN: ", l.isbn);
    leerTexto("Titulo: ", l.titulo, TAM_TITULO);
    leerTexto("Autor: ", l.autor, TAM_AUTOR);
    leerTexto("Categoria: ", l.categoria, TAM_CATEGORIA);
    l.anio = leerEntero("Anio de publicacion (1000-2100): ", 1000, 2100);
    l.ejemplares = leerEntero("Ejemplares disponibles (0-10000): ", 0, 10000);
    raiz = insertar(raiz, l, &ok);
    printf(ok ? "Libro registrado correctamente.\n" : "Error: codigo duplicado.\n");
    return raiz;
}
void opBuscar(Nodo *raiz) {
    printf("\n--- BUSCAR LIBRO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    int c = leerEntero("Codigo a buscar: ", 1, 999999);
    Nodo *n = buscar(raiz, c);
    if (n) mostrarLibro(&n->libro);
    else printf("No existe un libro con el codigo %d.\n", c);
}
Nodo *opEliminar(Nodo *raiz) {
    printf("\n--- ELIMINAR LIBRO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return raiz; }
    int c = leerEntero("Codigo a eliminar: ", 1, 999999);
    if (!buscar(raiz, c)) {
        printf("No existe un libro con el codigo %d.\n", c);
        return raiz;
    }
    raiz = eliminar(raiz, c);
    printf("Libro %d eliminado correctamente.\n", c);
    return raiz;
}
void opMostrarOrdenados(Nodo *raiz) {
    printf("\n--- LIBROS ORDENADOS POR CODIGO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    inordenLibros(raiz);
}
void opCantidad(Nodo *raiz) {
    printf("\nCantidad total de libros registrados: %d\n", contar(raiz));
}
void opMenor(Nodo *raiz) {
    printf("\n--- LIBRO CON MENOR CODIGO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    mostrarLibro(&minimo(raiz)->libro);
}
void opMayor(Nodo *raiz) {
    printf("\n--- LIBRO CON MAYOR CODIGO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    mostrarLibro(&maximo(raiz)->libro);
}
void opActualizar(Nodo *raiz) {
    printf("\n--- ACTUALIZAR LIBRO ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    int c = leerEntero("Codigo del libro a actualizar: ", 1, 999999);
    Nodo *n = buscar(raiz, c);
    if (!n) { printf("No existe un libro con el codigo %d.\n", c); return; }
    printf("Datos actuales:\n");
    mostrarLibro(&n->libro);
    printf("Ingrese los nuevos datos (el codigo no se modifica):\n");
    leerIsbn("ISBN: ", n->libro.isbn);
    leerTexto("Titulo: ", n->libro.titulo, TAM_TITULO);
    leerTexto("Autor: ", n->libro.autor, TAM_AUTOR);
    leerTexto("Categoria: ", n->libro.categoria, TAM_CATEGORIA);
    n->libro.anio = leerEntero("Anio de publicacion (1000-2100): ", 1000, 2100);
    n->libro.ejemplares = leerEntero("Ejemplares disponibles (0-10000): ", 0, 10000);
    printf("Libro actualizado correctamente.\n");
}
void opRecorrido(Nodo *raiz, int tipo) {
    const char *nombres[] = {"PREORDEN", "INORDEN", "POSTORDEN"};
    printf("\n--- RECORRIDO %s ---\n", nombres[tipo]);
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    if (tipo == 0) preorden(raiz);
    else if (tipo == 1) inorden(raiz);
    else postorden(raiz);
    printf("\n");
}
void opDibujar(Nodo *raiz) {
    printf("\n--- REPRESENTACION DEL ARBOL (raiz a la izquierda) ---\n");
    if (!raiz) { printf("El arbol esta vacio.\n"); return; }
    dibujarArbol(raiz, 0);
}
Nodo *cargarLibrosIniciales(Nodo *raiz) {
    Libro datos[10] = {
        {50, "978-0307474728", "Cien anios de soledad", "Gabriel Garcia Marquez", "Novela", 1967, 5},
        {30, "978-8420412146", "Don Quijote de la Mancha", "Miguel de Cervantes", "Clasico", 1605, 3},
        {70, "978-0451524935", "1984", "George Orwell", "Distopia", 1949, 7},
        {20, "978-0060850524", "Un mundo feliz", "Aldous Huxley", "Ciencia ficcion", 1932, 4},
        {40, "978-0141439518", "Orgullo y prejuicio", "Jane Austen", "Romance", 1813, 6},
        {60, "978-0743273565", "El gran Gatsby", "F. Scott Fitzgerald", "Novela", 1925, 2},
        {80, "978-0486280615", "Las aventuras de Huckleberry Finn", "Mark Twain", "Aventura", 1884, 8},
        {35, "978-0316769488", "El guardian entre el centeno", "J. D. Salinger", "Novela", 1951, 1},
        {65, "978-0061120084", "Matar a un ruisenor", "Harper Lee", "Drama", 1960, 9},
        {90, "978-0547928227", "El hobbit", "J. R. R. Tolkien", "Fantasia", 1937, 10}
    };
    int ok;
    for (int i = 0; i < 10; i++) raiz = insertar(raiz, datos[i], &ok);
    return raiz;
}
void mostrarMenu(void) {
    printf("\n====================================\n");
    printf("   SISTEMA DE BIBLIOTECA DIGITAL\n");
    printf("====================================\n");
    printf("1. Registrar libro\n");
    printf("2. Buscar libro\n");
    printf("3. Eliminar libro\n");
    printf("4. Mostrar libros ordenados\n");
    printf("5. Mostrar cantidad de libros\n");
    printf("6. Consultar libro con menor codigo\n");
    printf("7. Consultar libro con mayor codigo\n");
    printf("8. Actualizar informacion de libro\n");
    printf("9. Mostrar recorrido preorden\n");
    printf("10. Mostrar recorrido inorden\n");
    printf("11. Mostrar recorrido postorden\n");
    printf("12. Dibujar arbol (extra)\n");
    printf("0. Salir del sistema\n");
    printf("====================================\n");
}
int main(void) {
    Nodo *raiz = NULL;
    int opcion;
    raiz = cargarLibrosIniciales(raiz);
    printf("Se cargaron %d libros iniciales.\n", contar(raiz));

    do {
        mostrarMenu();
        opcion = leerEntero("Seleccione una opcion: ", 0, 12);
        switch (opcion) {
            case 1:  raiz = opRegistrar(raiz);   break;
            case 2:  opBuscar(raiz);             break;
            case 3:  raiz = opEliminar(raiz);    break;
            case 4:  opMostrarOrdenados(raiz);   break;
            case 5:  opCantidad(raiz);           break;
            case 6:  opMenor(raiz);              break;
            case 7:  opMayor(raiz);              break;
            case 8:  opActualizar(raiz);         break;
            case 9:  opRecorrido(raiz, 0);       break;
            case 10: opRecorrido(raiz, 1);       break;
            case 11: opRecorrido(raiz, 2);       break;
            case 12: opDibujar(raiz);            break;
            case 0:  printf("\nLiberando memoria y saliendo...\n"); break;
        }
    } while (opcion != 0);
    liberarArbol(raiz);
    raiz = NULL;
    return 0;
}
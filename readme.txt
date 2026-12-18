PRACTICA FINAL ED - SISTEMA DE GESTION DE MATRICULAS UNIVERSITARIAS
Estructuras de Datos - Universidad de Granada, curso 2026/27

Equipo:
- Lucas Aguayo Moreno
- Víctor Sánchez Ruiz
- Pablo Contreras Pérez

ESTRUCTURA DEL PROYECTO
  include/   cabeceras (.h)
  src/       implementaciones (.cpp)
  data/      ficheros de datos ficticios
  doc/       diseno (justificacion de estructuras), eficiencia y pruebas
  build/     generado al compilar (no se entrega)

COMPILAR Y EJECUTAR (Ubuntu, g++)
  make          compila; el ejecutable queda en build/bin/matriculas
  make run      compila y ejecuta con los ficheros de data/
  make doc      genera la documentacion Doxygen en build/doc/html
  make clean    borra build/
  make tgz      limpia y crea ../practicafinal.tgz

FICHEROS DE DATOS (data/)
  Una linea por registro y campos separados por ';', sin cabecera:
  estudiantes.txt: id;nombre
  asignaturas.txt: codigo;nombre;creditos
  matriculas.txt: id;codigo
  Contienen 30 estudiantes, 10 asignaturas y 61 matriculas validas.


1. QUE SE HA HECHO Y COMO

  Clases Estudiante y Asignatura (Pablo):
  - Asignatura guarda codigo, nombre y creditos. Su operator< compara solo el
    codigo, que es su identificador unico.
  - Estudiante guarda id, nombre y un set<string> con los codigos de las
    asignaturas en las que esta matriculado. Su operator< compara el id.
  - Constructores, getters, mostrar() y alta/baja de asignaturas del alumno
    usando el resultado de set::insert y set::erase.

  Clase SistemaMatriculas (Lucas):
  - map<int, Estudiante> estudiantes, set<Asignatura> asignaturas y
    map<string, set<int>> matriculas.
  - Altas y bajas de estudiantes, creacion y eliminacion de asignaturas,
    matricular/desmatricular, listados, consultas y carga de ficheros.
  - Las operaciones devuelven bool (true = correcta) y no imprimen errores;
    los mensajes los muestra el menu. Los listados si imprimen.
  - Cada asignatura que existe tiene siempre su entrada en matriculas, aunque
    sea con el set vacio. Asi, comprobar si una asignatura existe es buscar su
    codigo en matriculas.
  - Para buscar o borrar en set<Asignatura> se usa una asignatura temporal
    que solo tiene el codigo, porque operator< solo compara el codigo.
  - Si el estudiante o la asignatura no existen, matricular y desmatricular
    no modifican nada y devuelven false. Se busca siempre con find(), nunca
    con [], para no crear claves que no existen.
  - Al dar de baja un estudiante se borra su ID de todas las asignaturas; al
    eliminar una asignatura se quita su codigo de todos sus alumnos.
  - cargarFicheros lee cada fichero con getline usando ';' como separador. El
    primer campo es la condicion del bucle (si no se puede leer, el fichero
    ha terminado) y el ultimo se lee hasta el salto de linea. Cada registro
    se inserta llamando a altaEstudiante, crearAsignatura y matricular, asi
    se aplican las mismas comprobaciones que en el menu. Se cargan en ese
    orden porque una matricula necesita que existan su estudiante y su
    asignatura.

  Menu (Victor):
  - Una opcion por cada funcionalidad del apartado 2.1 del guion, mas
    "Estudiantes de una asignatura", que aparece en el codigo de ejemplo.
  - Segun el bool que devuelve cada operacion, el menu muestra un mensaje de
    exito o de error.
  - Control de errores de entrada: los numeros (IDs, creditos y opcion del
    menu) se leen con leerID(). Si no se escribe un numero, cin.clear()
    quita el estado de error, getline descarta lo escrito y se vuelve a
    pedir. Despues de leer el numero, otro getline limpia el resto de la
    linea para que el '\n' no estropee la siguiente lectura.
  - Los textos (codigos y nombres) se leen con getline porque pueden tener
    espacios, por ejemplo "Estructuras de Datos".
  - Si se elige una opcion que no existe, se avisa con un mensaje.
  - Al arrancar se cargan los ficheros de data/; tambien se pueden pasar
    otras rutas como argumentos (estudiantes, asignaturas, matriculas). Si la
    carga falla, se avisa por cerr y el programa sigue con el sistema vacio.

  Modulo opcional Estadisticas (Victor):
  - Clase Estadisticas (include/Estadisticas.h y src/Estadisticas.cpp). El
    constructor lee el sistema y guarda las matriculas como pares
    (id, asignatura) en un vector, y los estudiantes sin matricula en otro.
    Los metodos calculan las estadisticas a partir de ahi y las devuelven,
    y el main las imprime. El objeto se crea al elegir la opcion del menu
    para que los datos esten siempre actualizados.
  - Opciones 11 a 15 del menu: ranking de asignaturas por numero de alumnos
    (priority_queue), top n asignaturas con mas alumnos (vector), media de
    asignaturas por estudiante, estudiantes sin ninguna matricula (vector) y
    asignaturas en comun entre dos estudiantes (list).
  - En el main hay una funcion auxiliar por cada estadistica, para no
    llenar el switch de codigo.
  - La justificacion de cada estructura esta en doc/diseno.txt (apartado 7)
    y sus costes en doc/eficiencia.txt (apartado 5).

  La justificacion de cada estructura esta en doc/diseno.txt, el analisis de
  eficiencia en doc/eficiencia.txt y los casos de prueba en doc/pruebas.txt.

  Referencias:
  - Guion "Practica Final: Sistema de gestion de matriculas universitarias",
    DECSAI, Universidad de Granada, curso 2026/27.
  - Biblioteca estandar de C++ (std::set, std::map, std::string,
    std::vector, std::priority_queue, std::list).
  - Documentacion de Doxygen (https://www.doxygen.nl/).


2. PARTICIPACION DE CADA MIEMBRO
  - Lucas: SistemaMatriculas, carga de ficheros, analisis de eficiencia.
  - Victor: menu interactivo, control de errores de entrada, modulos opcionales.
  - Pablo: clases Estudiante y Asignatura, ficheros de datos, Doxyfile y
    plan de pruebas.
  - Todos: integracion, pruebas finales y defensa.


3. QUE NO FUNCIONA
  Todos los casos de doc/pruebas.txt dan el resultado esperado. Se conocen
  dos limitaciones del menu:
  - Si se cierra la entrada (Ctrl+D, o un fichero redirigido que se acaba),
    leerID() entra en un bucle infinito mostrando "Error: debes introducir
    un numero.", porque cin falla siempre y no se comprueba cin.eof().
  - En la opcion 15, si alguno de los IDs no existe, se muestra "No tienen
    ninguna asignatura en comun." en lugar de avisar de que el estudiante
    no existe.


4. USO DE LLM
  - Claude: genero el esqueleto inicial del proyecto (carpetas, cabeceras .h
    con la interfaz acordada, .cpp vacios, Makefile, Doxyfile y plantillas de
    doc/). Lucas lo uso ademas para resolver dudas de STL (iteradores, map,
    set) y de lectura de ficheros, revisar errores de su codigo, dar formato
    Doxygen a los comentarios, revisar el codigo de sus companeros y
    redactar la documentacion de doc/ y de este readme a partir de los
    comentarios del codigo (incluido el analisis de eficiencia). Tambien
    genero el codigo de los mensajes de exito y error del menu y el de
    pedir nombre y creditos al crear una asignatura.
  - ChatGPT (Pablo): apoyo para planificar la forma de trabajar.
  - NotebookLM (Pablo): repaso de conceptos y preparacion de un resumen de
    las funciones previstas.
  - Codex (Pablo): ejecucion asistida de partes de su modulo.
  - Claude (Victor): para el esquema del modulo de estadisticas y para
    dudas sobre metodos, siempre como consulta y nunca para programar.
  Justificacion: los LLM se han usado como apoyo para organizar el
  trabajo, resolver dudas, revisar errores y redactar la documentacion. El
  codigo ha sido revisado, probado y entendido por el equipo, que es
  responsable de todo lo entregado y lo defiende.
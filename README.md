<h1>Conceptos de Programación en C</h1>

<h2>Compilar y ejecutar desde VS Code</h2>
<ul>
  <li><strong>Windows:</strong> Instala GCC y GDB (por ejemplo, con MinGW-w64 o MSYS2) y agrega sus carpetas <code>bin</code> al <code>PATH</code>. Usa <kbd>F5</kbd> para compilar el archivo activo como <code>.exe</code> e iniciar la depuración.</li>
  <li><strong>Linux:</strong> Instala <code>gcc</code>, <code>gdb</code> y <code>konsole</code>. Usa <kbd>F5</kbd> para depurar, o ejecuta la tarea <strong>Compilar y ejecutar en Konsole</strong> desde la paleta de tareas.</li>
</ul>

<h2>Recursividad</h2>

<h3>1. Definición General</h3>
<p>
  Se habla de recursividad, tanto en el ámbito informático como en el matemático, cuando se define algo (un objeto, función, propiedad u operación) en función de sí mismo.
</p>

<h3>2. Definición en Matemáticas y Programación</h3>
<ul>
  <li>
    <strong>En matemáticas:</strong> Es una relación especial que establece que para todo valor en un dominio (o conjunto A) existe un único valor en el contradominio (o conjunto B) llamado imagen.
  </li>
  <li>
    <strong>En programación:</strong> Supone la posibilidad de permitir que un subprograma (programa o función) realice llamadas a sí mismo. Asimismo, permite definir estructuras de datos recursivas.
  </li>
</ul>

<h3>3. ¿Cómo funciona un procedimiento recursivo?</h3>
<ul>
  <li>
    <strong>Llamadas repetitivas:</strong> El procedimiento recurre a utilizar la misma función para buscar un valor o una imagen (por ejemplo, el valor de <var>X</var>).
  </li>
  <li>
    <strong>Iteración de la función:</strong> Se recurre a la función <var>N</var> veces hasta llegar a un punto donde no se volverá a llamar.
  </li>
  <li>
    <strong>Punto de finalización:</strong> Este punto donde se detienen las llamadas se conoce como <em>condición degenerada</em> o <em>condición de parada (stop)</em>, y es el momento exacto en el que se acaba la recursividad.
  </li>
</ul>

<h3>4. Recursividad Indirecta</h3>
<p>
  La recursividad también puede ser de tipo indirecta. Se presenta cuando se tiene un procedimiento <var>P</var> que llama a otro procedimiento <var>Q</var>, y este último (<var>Q</var>), a su vez, vuelve a llamar a <var>P</var>. Al igual que la recursividad directa, estos casos requieren obligatoriamente de una condición de parada o <em>stop</em>.
</p>

<h3>5. ¿Cuándo se debe usar la recursividad?</h3>
<p>Se establecen dos escenarios principales para su implementación:</p>
<ul>
  <li>Cuando no exista una solución iterativa que sea clara y simple.</li>
  <li>Cuando el algoritmo sea claramente recursivo.</li>
</ul>

---
<h2>Punteros</h2>

<h3>1. Definición de Puntero y Dirección de Memoria</h3>
<ul>
  <li>
    <strong>Dirección de memoria:</strong> Es la zona de memoria donde se guarda el valor de una variable. En tus apuntes aparece referido como <em>"punteo"</em> (puntero).
  </li>
  <li>
    <strong>Puntero:</strong> Es una variable que contiene una dirección de memoria (por ejemplo, la dirección de otra variable).
  </li>
  <li>
    <strong>Cuidado al programar:</strong> Los punteros permiten trabajar directamente en la memoria de la computadora. Hay que tener mucho cuidado porque, si falla la validación o el vaciado del <em>buffer</em>, puede generarse <em>"basura"</em> en segundo plano y comprometer zonas críticas como el sector cero del disco.
  </li>
</ul>

<h3>2. Operadores y su Significado</h3>
<ul>
  <li>
    <strong>Asterisco (<code>*</code> o <em>"atritico"</em>):</strong> Significa <em>"en la dirección de"</em>. Cumple una doble función: declarar una variable puntero y acceder al contenido almacenado en esa dirección de memoria (por ejemplo, <var>*P</var>).
  </li>
  <li>
    <strong>Ampersand (<code>&amp;</code> o <em>"Aperson"</em> / <em>"Aferson"</em> / <em>"A B"</em>):</strong> Significa <em>"dirección de"</em>. Colocado delante de una variable normal, devuelve la dirección de memoria donde está guardada dicha variable.
  </li>
</ul>

<h3>3. Reglas de Uso de un Puntero</h3>
<p>Reglas dictadas en clase para trabajar con punteros:</p>
<ol>
  <li>El símbolo asterisco (<code>*</code>) se usa para definir un tipo de puntero.</li>
  <li>El símbolo asterisco (<code>*</code>) se usa para acceder al valor que guarda un puntero.</li>
  <li>Cuando un parámetro es de entrada/salida en el prototipo y cabecera de una función, se indica como puntero poniendo un asterisco delante de la variable.</li>
  <li>En el cuerpo de la función, los argumentos que son punteros/referencias se usan con un asterisco delante.</li>
  <li>Los asteriscos se emplean principalmente en las funciones.</li>
  <li>El símbolo <code>&amp;</code> (<em>"Aperson"</em>) se usa para indicar la dirección de una variable.</li>
  <li>El símbolo <code>&amp;</code> se usa en la invocación de funciones delante de los parámetros de entrada/salida.</li>
  <li>El <code>&amp;</code> (<em>"Aperson"</em>) se utiliza principalmente en el programa principal (<code>main</code>).</li>
</ol>
<p>
  <strong>En resumen:</strong> Los punteros (<code>*</code>) se usan en funciones y el operador de dirección (<code>&amp;</code>) en el programa principal.
</p>

<h3>4. Declaración y Espacio en Memoria</h3>
<p>
  Las variables de tipo puntero se declaran con el formato: <code>Tipo *nombre_variable</code>.
</p>
<ul>
  <li>
    <strong>Ejemplos de declaración:</strong> <code>char *M</code>, <code>int *N</code> y <code>float *P</code>.
  </li>
  <li>
    <strong>Aclaración importante:</strong> En <code>char *M</code>, <code>int *N</code> y <code>float *P</code>, el tipo base indica el tipo de dato al que apunta el puntero, no que el puntero en sí sea un <code>char</code>, <code>int</code> o <code>float</code> (su tamaño propio depende de la arquitectura, por ejemplo 32 o 64 bits).
  </li>
  <li>
    <strong>Espacio según el tipo:</strong> En los apuntes se menciona el tamaño del dato apuntado en bytes (por ejemplo, 1 byte para <code>char</code>, 2 bytes para <code>int</code> en arquitecturas de 16 bits, y 4 bytes para <code>float</code>; también se comentó el uso de <code>float</code> y <code>double</code> con lógica similar).
  </li>
</ul>

<h3>5. Ejemplos Prácticos</h3>
<ul>
  <li>
    <strong>Direccionamiento en memoria:</strong> Si en la dirección <code>1388</code> se guarda el valor <code>1393</code>, y en la dirección <code>1393</code> está el dato real, el puntero en <code>1388</code> apunta al dato guardado en <code>1393</code>.
  </li>
  <li>
    <strong>Asignación indirecta:</strong> Tras declarar las variables, hacer <code>*P = M</code> guarda el valor de <var>M</var> en la dirección de memoria apuntada por <var>P</var>, logrando de forma indirecta lo que en asignación directa sería algo como <code>int valor = 100;</code>.
  </li>
  <li>
    <strong>Visualización con <code>%p</code> (Porcentaje P):</strong> Especificador de formato en funciones como <code>printf</code> para mostrar direcciones de memoria en hexadecimal (por ejemplo, la dirección almacenada por un puntero).
  </li>
  <li>
    <strong>Uso de <code>%n</code> (Porcentaje N):</strong> Especificador de formato en <code>printf</code> que guarda en la variable puntero indicada la cantidad de caracteres escritos hasta ese punto en la salida (por ejemplo, al imprimir una frase como <em>"se han escrito 11 caracteres"</em>).
  </li>
</ul>

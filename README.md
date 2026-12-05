<h1>Conceptos de Programación en C</h1>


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

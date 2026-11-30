# Requisitos funcionales

## Alcance funcional

- **RF01.** Cargar al iniciar el sistema cinco libros iniciales con código, título, autor, precio, cantidad y estado.
- **RF02.** Mostrar un menú con las opciones: registrar libros, consultar libros, vender libros, resumen del día y salir.
- **RF03.** Permitir registrar nuevos libros hasta un máximo de 50 registros.
- **RF04.** Validar que el código del nuevo libro tenga cuatro cifras, esté comprendido entre 1000 y 9999 y no esté repetido.
- **RF05.** Solicitar y almacenar el título, autor, precio y cantidad disponible de cada nuevo libro.
- **RF06.** Validar que el precio sea mayor que cero y que la cantidad disponible sea mayor o igual que cero.
- **RF07.** Mostrar el estado inicial del libro como `Disponible` cuando tenga unidades o `Agotado` cuando tenga cero unidades.
- **RF08.** Consultar y mostrar la lista de libros con código, título, autor, precio, cantidad disponible y estado.
- **RF09.** Buscar un libro por su código.
- **RF10.** Permitir vender ejemplares indicando el código del libro y la cantidad solicitada.
- **RF11.** Validar que la cantidad de venta sea mayor que cero y que exista suficiente stock disponible.
- **RF12.** Solicitar si el comprador es profesor antes de calcular el importe de la venta.
- **RF13.** Aplicar un descuento del 10 % al total cuando el comprador sea profesor y compre al menos tres ejemplares.
- **RF14.** Mostrar el subtotal, el descuento aplicado y el total a pagar de cada venta.
- **RF15.** Reducir el stock vendido y cambiar el estado del libro a `Agotado` cuando alcance cero unidades.
- **RF16.** Acumular el total recaudado, el número de ventas realizadas y la cantidad total de ejemplares vendidos.
- **RF17.** Registrar cuántos ejemplares se han vendido de cada libro para identificar los más vendidos.
- **RF18.** Mostrar el resumen del día con el total recaudado, ventas realizadas, ejemplares vendidos y libros más vendidos.
- **RF19.** Mostrar una lista de reposición cuando los libros tengan dos ejemplares o menos.
- **RF20.** Permitir finalizar la ejecución mediante la opción de salir y tratar las opciones no válidas del menú.

## Fuera de alcance

- **FO01.** Persistencia de datos en archivos o base de datos: la información se mantiene únicamente mientras el programa está en ejecución.
- **FO02.** Acceso desde una interfaz gráfica o aplicación web; el sistema funciona mediante menú en consola.
- **FO03.** Autenticación de usuarios, gestión de permisos o control de cajas.
- **FO04.** Facturación, impresión de comprobantes, registros fiscales o devolución de libros.
- **FO05.** Métodos de pago, integración con pasarelas o manejo de cambios y efectivo recibido.
- **FO06.** Consulta por criterios adicionales distintos del código del libro.
- **FO07.** Ordenamiento, filtrado, edición o eliminación de libros.
- **FO08.** Historial detallado de ventas con fecha, hora y datos del cliente.
- **FO09.** Operación de reposición desde el menú principal. Aunque existen funciones internas para ingresar mercadería y generar alertas de bajo stock, no están integradas como opciones del menú.
- **FO10.** Control de fechas o cierre automático del resumen al terminar un día.

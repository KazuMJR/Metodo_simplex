import math

# === VARIABLES GLOBALES ===
cant_variables_decision = 0
restricciones = 0
funcion_objetivo = []
n_restric = []
tabla_iteraciones = []
variables_base = []  # Para controlar las variables básicas (Z, X3, X4...)
funcion_original = []  # Guardar los coeficientes originales para calcular Z


# === FUNCIONES ===

def datos_simples():
    global cant_variables_decision, restricciones
    while True:
        cant_variables_decision = int(input("\nCuantas variables de decision tiene el problema: "))
        restricciones = int(input("\n¿Cuantas restricciones?: "))
        repetir = int(input("\n¿Desea reingresar de nuevo los datos? 1 = si, 0 = no: "))
        if repetir == 0:
            break


def peticion_datos_metodo():
    global funcion_objetivo, n_restric, funcion_original
    print("\nIngrese los datos de la Funcion Objetivo y las restricciones:\n")

    funcion_objetivo = []
    print("Funcion Objetivo Z:")
    print("----------------------------------------------------")
    for i in range(cant_variables_decision):
        valor = float(input(f"\tX{i+1} = "))
        funcion_objetivo.append(valor)
    funcion_original = funcion_objetivo[:]  # Guardar copia original
    print("----------------------------------------------------\n")

    print("Restricciones:")
    n_restric = []
    for i in range(restricciones):
        print("----------------------------------------------------")
        print(f"R{i+1}:")
        fila = []
        for j in range(cant_variables_decision):
            valor = float(input(f"\tX{j+1} = "))
            fila.append(valor)
        termino = float(input("Termino Independiente: <= "))
        fila.extend([0] * restricciones)
        fila.append(termino)
        n_restric.append(fila)
    print("----------------------------------------------------\n")


def variables_holgura():
    global n_restric, cant_variables_decision, variables_base
    for i in range(restricciones):
        n_restric[i][cant_variables_decision + i] = 1
    # Variables básicas iniciales: Z, X3, X4, ...
    variables_base = ["Z"] + [f"X{cant_variables_decision + i + 1}" for i in range(restricciones)]
    cant_variables_decision += restricciones


def funcion_objetivo_invertida():
    global funcion_objetivo
    funcion_objetivo = [-1 * x for x in funcion_objetivo]
    while len(funcion_objetivo) < cant_variables_decision + 1:
        funcion_objetivo.append(0)


def matriz_iteracion():
    global tabla_iteraciones
    tabla_iteraciones = []
    tabla_iteraciones.append(funcion_objetivo[:])
    for i in range(restricciones):
        tabla_iteraciones.append(n_restric[i][:])


def formato_numero(valor):
    if valor == int(valor):
        return str(int(valor))
    else:
        return f"{valor:.2f}".rstrip('0').rstrip('.')


def imprimir_tabla():
    global tabla_iteraciones, variables_base
    if not hasattr(imprimir_tabla, "iteracion"):
        imprimir_tabla.iteracion = 1

    print(f"\nIteracion {imprimir_tabla.iteracion}")
    print("--------------------------------------------------------------------------------------------------------")
    print("VarBase", end='')
    for i in range(cant_variables_decision):
        print(f" |\tX{i+1}\t", end='')
    print(" |\tZ")

    for idx, fila in enumerate(tabla_iteraciones):
        print(f"{variables_base[idx]:<7}", end='')
        for valor in fila:
            print(f" |\t{formato_numero(valor)}\t", end='')
        print()
    print("--------------------------------------------------------------------------------------------------------\n")
    imprimir_tabla.iteracion += 1


def metodo_simplex():
    global tabla_iteraciones, variables_base

    imprimir_tabla()

    menor_columna = float('inf')
    menor_fila = float('inf')
    posicion_columna = -1
    posicion_fila = -1

    # Encontrar la columna pivote (el valor más negativo en Z)
    for i in range(cant_variables_decision):
        if tabla_iteraciones[0][i] < menor_columna:
            menor_columna = tabla_iteraciones[0][i]
            posicion_columna = i

    # Encontrar la fila pivote
    for i in range(1, restricciones + 1):
        if tabla_iteraciones[i][posicion_columna] > 0:
            menor_valor = tabla_iteraciones[i][-1] / tabla_iteraciones[i][posicion_columna]
            if menor_valor < menor_fila:
                menor_fila = menor_valor
                posicion_fila = i

    if posicion_fila == -1 or posicion_columna == -1:
        print("No se encontro solucion optima.")
        return

    # Mostrar cambio de variable base
    variable_entrante = f"X{posicion_columna + 1}"
    variable_saliente = variables_base[posicion_fila]
    print(f"-->  {variable_saliente} = {variable_entrante}\n")
    variables_base[posicion_fila] = variable_entrante

    pivote_principal = tabla_iteraciones[posicion_fila][posicion_columna]
    tabla_iteraciones[posicion_fila] = [x / pivote_principal for x in tabla_iteraciones[posicion_fila]]

    # Ajustar el resto de filas
    for i in range(len(tabla_iteraciones)):
        if i != posicion_fila:
            pivote = tabla_iteraciones[i][posicion_columna]
            if pivote != 0:
                nueva_fila = tabla_iteraciones[i][:]
                for j in range(len(nueva_fila)):
                    nueva_fila[j] -= pivote * tabla_iteraciones[posicion_fila][j]
                tabla_iteraciones[i] = nueva_fila

    # Verificar si ya es óptimo
    optimo = all(x >= 0 for x in tabla_iteraciones[0][:cant_variables_decision])

    if not optimo:
        metodo_simplex()
    else:
        imprimir_tabla()
        print("Solución óptima encontrada.\n")
        mostrar_resultados_finales()


def mostrar_resultados_finales():
    global variables_base, tabla_iteraciones, funcion_original

    print("=== RESULTADOS FINALES ===")
    resultados = {}
    for i in range(1, len(variables_base)):
        if variables_base[i].startswith("X"):
            resultados[variables_base[i]] = tabla_iteraciones[i][-1]

    # Variables no básicas = 0
    for i in range(1, cant_variables_decision + 1):
        var = f"X{i}"
        if var not in resultados:
            resultados[var] = 0

    # Calcular Z con la función original
    Z = 0
    expresion = "F.O. = "
    sustitucion = "F.O. = "

    for i, coef in enumerate(funcion_original):
        expresion += f"{formato_numero(coef)}X{i+1}"
        sustitucion += f"{formato_numero(coef)}({formato_numero(resultados[f'X{i+1}'])})"
        Z += coef * resultados[f"X{i+1}"]
        if i < len(funcion_original) - 1:
            expresion += " + "
            sustitucion += " + "

    for var, val in sorted(resultados.items()):
        print(f"{var} = {formato_numero(val)}")

    print("\n--- FUNCIÓN OBJETIVO ---")
    print(expresion)
    print(sustitucion)
    print(f"F.O. = {formato_numero(Z)}")
    print("=============================\n")


# === FUNCIÓN PRINCIPAL ===
def main():
    datos_simples()
    peticion_datos_metodo()
    variables_holgura()
    funcion_objetivo_invertida()
    matriz_iteracion()
    metodo_simplex()


if __name__ == "__main__":
    main()

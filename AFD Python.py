import os

def cargar_afd(conf_file):
    with open(conf_file, "r") as f:
        lineas = [line.strip() for line in f if line.strip() and not line.startswith("#")]

    Q = lineas[0].split("=")[1].strip().split(",")
    Sigma = lineas[1].split("=")[1].strip().split(",")
    q0 = lineas[2].strip()
    F = lineas[3].split("=")[1].strip().split(",")

    delta = {}
    for linea in lineas[4:]:
        izquierda, destino = linea.split("->")
        estado, simbolo = izquierda.split(",")
        delta[(estado.strip(), simbolo.strip())] = destino.strip()

    return Q, Sigma, delta, q0, F


def evaluar_cadena(cadena, Q, Sigma, delta, q0, F):
    estado = q0
    for simbolo in cadena:
        if simbolo not in Sigma:   # símbolo fuera del alfabeto
            return False
        if (estado, simbolo) not in delta:  # transición inexistente
            return False
        estado = delta[(estado, simbolo)]
    return estado in F


def main():
    # Carpeta donde está el script
    base_dir = os.path.dirname(os.path.abspath(__file__))
    conf_file = os.path.join(base_dir, "Conf.txt")
    cadenas_file = os.path.join(base_dir, "Cadenas.txt")

    # Cargar configuración
    Q, Sigma, delta, q0, F = cargar_afd(conf_file)

    # Leer cadenas
    with open(cadenas_file, "r") as f:
        cadenas = [line.strip() for line in f if line.strip()]

    print("\n=== Resultados ===")
    for cadena in cadenas:
        aceptada = evaluar_cadena(cadena, Q, Sigma, delta, q0, F)
        print(f"{cadena} -> {' Aceptada' if aceptada else ' Rechazada'}")


if __name__ == "__main__":
    main()

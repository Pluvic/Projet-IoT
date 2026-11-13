import os
import sys
import serial

if len(sys.argv) != 3:
    print("Usage : python collecte.py <port> <label>")
    print("Exemple : python collecte.py COM5 cercle")
    sys.exit(1)

port, label = sys.argv[1], sys.argv[2]
dossier = os.path.join("data", label)
os.makedirs(dossier, exist_ok=True)

# Numéro du prochain fichier (on ne réécrase jamais les anciens)
index = len([f for f in os.listdir(dossier) if f.endswith(".csv")]) + 1

ser = serial.Serial(port, 115200, timeout=1)
print(f"Label '{label}' : {index - 1} exemples existants.")
print("Maintiens le bouton, fais le geste, relâche. Ctrl+C pour arrêter.")

enregistrement = False
lignes = []

try:
    while True:
        ligne = ser.readline().decode(errors="ignore").strip()
        if not ligne:
            continue

        if ligne == "START":
            enregistrement = True
            lignes = []
        elif ligne == "END":
            enregistrement = False
            if len(lignes) < 20:
                print(f"Ignoré (trop court : {len(lignes)} mesures)")
                continue
            nom = os.path.join(dossier, f"{label}_{index:03d}.csv")
            with open(nom, "w") as f:
                f.write("ax,ay,az,gx,gy,gz\n")
                f.write("\n".join(lignes) + "\n")
            print(f"Enregistré : {nom} ({len(lignes)} mesures)")
            index += 1
        elif enregistrement:
            if len(ligne.split(",")) == 6:
                lignes.append(ligne)
        else:
            print(ligne)  # messages de la carte (PRET, erreurs...)
except KeyboardInterrupt:
    print("\nFin de la collecte.")
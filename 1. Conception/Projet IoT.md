## Description
L'objectif est de faire un coffre en carton avec un système d'ouverture au moyen de reconnaissance de geste. Le coffre sera donc équipé d'un moyen de fermeture. Il aura également une petite led permettant d'indiquer si l'essai d'un code est correct (la led s'allumera en vert) ou si il est mauvais (la led clignotera en rouge). 

Pour ouvrir le coffre, nous utiliserons une télécommande qui communiquera avec le coffre pour lui transmettre les gestes effectués. Pour définir des gestes, nous utiliserons les capteurs interne à l'arduino d'accéléromètre et gyroscope.
## Matériels nécéssaire
### Partie Coffre
- 1x Arduino Nano (avec bluetooth)
- 1x Servomoteur (ex: Micro Servo SG90) : S'occupera de la rotation pour l'ouverture du coffre
- 1x Led : indicateur de validation et rejet d'un code
- Des résistances : Pour ne pas griller la led, ni les broches de l'arduino.
- 1x Source d'alimetation (Cable ou batterie ?)
### Partie télécommande
- 1x Arduino Nano (avec Bluetooth, Gyroscope et Accéléromètre)
- 1x Bouton poussoir: Pour indiquer à l'Arduino quand on commence à faire notre geste.
- 1x Résistance de 10k Ohms
- 1x Source d'alimentation (De préférence portable mais peut être un cable)
### Matériaux de constructions
- Carton
- Pistolet à colle ou colle forte ou scotch
- Ciseaux ou cutterq
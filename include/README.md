Système de test le console Matrice

Description

Ce projet est un système de test interactif pour Arduino qui utilise une matrice LED pour afficher l’état de divers composants électroniques. Il permet de tester et visualiser en temps réel l’état des boutons, encodeurs rotatifs, capteurs de lumière et potentiomètres.

Connexions

- **PORTC** : Boutons-poussoirs (HAUT, BAS, GAUCHE, DROITE, A, B, C) avec résistances pull-up activées
- **PORTG** : Bouton encodeur + broches DEL1 RGB
- **PORTE** : Encodeur rotatif (canaux A et B)
- **PORTL** : DEL2 et DEL3 RGB
- **PORTA** : Photocellule
- **Entrées analogiques** : Photocellule et Potentiomètre

Fonctionnalités

Machine à états

Le système fonctionne selon 3 états :

1. État DEBUT (Initialisation)

- Affiche une séquence d’animation au démarrage :
 - Fond bleu avec un X rouge
 - Cercle vert
 - Cercle jaune rempli
- Initialise l’interface de test avec tous les boutons affichés
- Affiche les valeurs initiales des capteurs

2. État TEST (Mode test)

- **Boutons directionnels** : Affichés comme cercles blancs (vides = relâchés, pleins = appuyés)
- **Bouton A** : Cercle vert, contrôle les LEDs vertes (DEL1VA, DEL2VA, DEL3VA)
- **Bouton B** : Cercle rouge, contrôle les LEDs rouges (DEL1RA, DEL2RA, DEL3RA)
- **Bouton C** : Cercle bleu, contrôle les LEDs bleues (DEL1BA, DEL2BA, DEL3BA)
- **Bouton EN** : Cercle cyan, réinitialise l’encodeur à 0
- **Encodeur rotatif** : Valeur affichée en haut à gauche (0-255)
- **Photocellule** : Valeur affichée au milieu à gauche (0-255)
- **Potentiomètre** : Valeur affichée en bas à gauche (0-255)
- **Combinaison spéciale** : EN + C → Lance l’animation

3. État ANIMATION

- Séquence colorée : Bleu → Vert → Rouge
- Retour automatique à l’état TEST

Affichage sur matrice LED


Position (0,0)   : Valeur de l'encodeur
Position (0,10)  : Valeur de la photocellule
Position (0,20)  : Valeur du potentiomètre
Position (20-56) : Représentation visuelle des boutons

Sortie série

- Envoie la valeur de l’encodeur sur le port série à 9600 bauds

Structure du code:

#Variables globales:

- encoderVal : Valeur volatile de l’encodeur (modifiée par interruption)
- etatDuTest : État actuel de la machine à états

#Fonctions principales:

##Affichage

- afficheBoutons() : Dessine l’état d’un bouton sur la matrice
- affiche_encodeur() : Affiche et met à jour la valeur de l’encodeur
- afficherCapteur() : Affiche les valeurs initiales des capteurs

##Lecture des entrées

- lireBoutonsDebug() : Lit tous les boutons avec anti-rebond logiciel
- lireBouton() : Retourne le code du bouton actuellement appuyé
- encodeur() : Routine d’interruption pour l’encodeur rotatif (ISR)
- lirePhotocell() : Lit et affiche la photocellule avec seuil anti-scintillement
- lirePotentionmetre() : Lit et affiche le potentiomètre avec seuil

##Machine à états

- etatDebut() : Initialisation et animation de démarrage
- test1() : Mode test continu
- anim() : Séquence d’animation colorée

##Configuration

- setup() : Initialisation du matériel et des interruptions
- loop() : Boucle principale exécutant la machine à états

    
##Démarrage

1. À la mise sous tension, le système affiche une séquence d’animation
2. L’interface de test s’affiche automatiquement
3. Tous les composants peuvent être testés visuellement

##Tests

- Boutons : Appuyez sur chaque bouton pour voir sa représentation s’illuminer
- LEDs RGB : Appuyez sur A, B ou C pour allumer les LEDs correspondantes
- Encodeur : Tournez l’encodeur pour voir la valeur changer (0-255)
- Encodeur reset : Appuyez sur le bouton EN pour réinitialiser à 0
- Capteurs : Les valeurs s’actualisent automatiquement en temps réel
- Animation : Maintenez EN + C simultanément pour lancer l’animation

##Moniteur série

Ouvrez le moniteur série à 9600 bauds pour voir la valeur de l’encodeur en continu.

Configuration des broches:

##Sorties digitales

DDRG = B00000111;    // DEL1 RVB (broches 0-2 de PORTG)
DDRL = B11111100;    // DEL2 et DEL3 RVB (broches 2-7 de PORTL)
DDRE = B0010100;     // Encodeur (broches 2 et 4 de PORTE)

##Entrées digitales avec pull-up

DDRC = B00000000;    // Boutons (PORTC bits 1-7)
PORTC = B11111110;   // Active les résistances pull-up
PORTG bit 5;         // Bouton encodeur

##Entrées analogiques

- PHOTOCELL : Photocellule (défini dans defines_matrix.h)
- PM : Potentiomètre (défini dans defines_matrix.h)

##Interruptions

- INT1 (Interruption 1) : Encodeur canal A (front montant)

Notes techniques

##Anti-rebond

- Boutons : Anti-rebond logiciel par détection de changement d’état
- Capteurs analogiques : Seuils de filtrage (5 pour photocellule, 2 pour potentiomètre)

##Rafraîchissement

- Temps de rafraîchissement des boutons contrôlé par TEMPS_RAFRAICHISSEMENT_BOUTON
- Les capteurs ne se mettent à jour que si le changement dépasse le seuil

##Encodeur

- Valeur wrap-around : 0 ↔ 255
- Interruption sur front montant du canal A
- Direction déterminée par l’état du canal B

## Auteur et licence

Ce projet est fourni à des fins éducatives et de test de matériel Arduino.

## Version

- **Version actuelle** : 1.0
- **Date** : 2025
- **Plateforme** : Arduino Mega
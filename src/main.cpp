#include <Arduino.h>
#include <defines_matrix.h>

// ============================================================================
// VARIABLES GLOBALES
// ============================================================================

volatile long encoderVal = 0; // Valeur de l'encodeur rotatif

enum TEST_MACHINE
{
  DEBUT,      // État d'initialisation
  TEST,       // État de test des composants
  ANIMATION   // État d'animation
};

TEST_MACHINE etatDuTest = DEBUT; // État actuel de la machine à états

// ============================================================================
// FONCTIONS D'AFFICHAGE - INTERFACE VISUELLE
// ============================================================================

/**
 * Affiche l'état d'un bouton sur la matrice LED
 * param bouton - Code du bouton (HAUT, BAS, GAUCHE, DROITE, A, B, C, EN)
 * param isFull - true = bouton appuyé (cercle plein), false = relâché (cercle vide)
 * param skipRefresh - true = ignore le délai de rafraîchissement
 */
void afficheBoutons(int bouton, bool isFull, bool skipRefresh = true)
{
  static unsigned long ancienRafraichissement = 0;

  if ((millis() - ancienRafraichissement) >= TEMPS_RAFRAICHISSEMENT_BOUTON || skipRefresh)
  {
    ancienRafraichissement = millis();

    switch (bouton)
    {
    case HAUT:
      if (isFull)
      {
        matrix.fillCircle(27, 11, 2, matrix.Color333(7, 7, 7));
      }
      else
      {
        matrix.fillCircle(27, 11, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(27, 11, 2, matrix.Color333(7, 7, 7));
      }
      break;

    case BAS:
      if (isFull)
      {
        matrix.fillCircle(27, 21, 2, matrix.Color333(7, 7, 7));
      }
      else
      {
        matrix.fillCircle(27, 21, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(27, 21, 2, matrix.Color333(7, 7, 7));
      }
      break;

    case GAUCHE:
      if (isFull)
      {
        matrix.fillCircle(22, 16, 2, matrix.Color333(7, 7, 7));
      }
      else
      {
        matrix.fillCircle(22, 16, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(22, 16, 2, matrix.Color333(7, 7, 7));
      }
      break;

    case DROITE:
      if (isFull)
      {
        matrix.fillCircle(32, 16, 2, matrix.Color333(7, 7, 7));
      }
      else
      {
        matrix.fillCircle(32, 16, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(32, 16, 2, matrix.Color333(7, 7, 7));
      }
      break;

    case A:
      if (isFull)
      {
        matrix.fillCircle(42, 20, 2, matrix.Color333(0, 0, 7));
      }
      else
      {
        matrix.fillCircle(42, 20, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(42, 20, 2, matrix.Color333(0, 0, 7));
      }
      break;

    case B:
      if (isFull)
      {
        matrix.fillCircle(48, 12, 2, matrix.Color333(7, 0, 0));
      }
      else
      {
        matrix.fillCircle(48, 12, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(48, 12, 2, matrix.Color333(7, 0, 0));
      }
      break;

    case C:
      if (isFull)
      {
        matrix.fillCircle(56, 12, 2, matrix.Color333(0, 7, 0));
      }
      else
      {
        matrix.fillCircle(56, 12, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(56, 12, 2, matrix.Color333(0, 7, 0));
      }
      break;

    case EN:
      if (isFull)
      {
        matrix.fillCircle(20, 6, 2, matrix.Color333(0, 7, 7));
      }
      else
      {
        matrix.fillCircle(20, 6, 2, matrix.Color333(0, 0, 0));
        matrix.drawCircle(20, 6, 2, matrix.Color333(0, 7, 7));
      }
      break;
    }
  }
}

/*
 * Affiche la valeur de l'encodeur sur la matrice LED
 * Met à jour uniquement si la valeur a changé
 */
void affiche_encodeur()
{
  static long Oldvalue = 0;

  if (encoderVal != Oldvalue)
  {
    // Efface l'ancienne valeur
    matrix.setCursor(0, 0);
    matrix.setTextColor(matrix.Color333(0, 0, 0));
    matrix.print(Oldvalue);
    Oldvalue = encoderVal;
  }
  else
  {
    // Affiche la valeur actuelle
    matrix.setCursor(0, 0);
    matrix.setTextColor(matrix.Color333(0, 0, 7));
    matrix.print(encoderVal);
  }

  // Gestion du wrap-around (0-255)
  if (encoderVal < 0)
  {
    encoderVal = 255;
  }
  if (encoderVal > 255)
  {
    encoderVal = 0;
  }
}

/*
 * Affiche les valeurs initiales des capteurs analogiques
 * Utilisé lors de l'initialisation de l'écran
 */
void afficherCapteur()
{
  // Affiche la valeur de la photocellule
  int sensorValue = analogRead(PHOTOCELL);
  int sensAns = sensorValue / 4;
  matrix.setCursor(0, 10);
  matrix.setTextColor(matrix.Color333(0, 0, 7));
  matrix.print(sensAns);

  // Affiche la valeur du potentiomètre
  int pmVal = analogRead(PM);
  int pmans = pmVal / 4;
  matrix.setCursor(0, 20);
  matrix.setTextColor(matrix.Color333(0, 0, 7));
  matrix.print(pmans);
}

/*
 * Lit l'état de tous les boutons et met à jour l'affichage et les LEDs
 * Détecte les changements d'état avec anti-rebond logiciel
 */
void lireBoutonsDebug()
{
  static bool old_btn_haut = 0;
  static bool old_btn_bas = 0;
  static bool old_btn_gauche = 0;
  static bool old_btn_droite = 0;
  static bool old_btn_a = 0;
  static bool old_btn_b = 0;
  static bool old_btn_c = 0;
  static bool old_btn_encodeur = 0;

  // Bouton HAUT
  if (!isBitSet(PINC, BTN_HAUT) && old_btn_haut == 1)
  {
    afficheBoutons(HAUT, true);
    old_btn_haut = 0;
  }
  else if (isBitSet(PINC, BTN_HAUT) && old_btn_haut == 0)
  {
    afficheBoutons(HAUT, false);
    old_btn_haut = 1;
  }

  // Bouton BAS
  if (!isBitSet(PINC, BTN_BAS) && old_btn_bas == 1)
  {
    afficheBoutons(BAS, true);
    old_btn_bas = 0;
  }
  else if (isBitSet(PINC, BTN_BAS) && old_btn_bas == 0)
  {
    afficheBoutons(BAS, false);
    old_btn_bas = 1;
  }

  // Bouton GAUCHE
  if (!isBitSet(PINC, BTN_GAUCHE) && old_btn_gauche == 1)
  {
    afficheBoutons(GAUCHE, true);
    old_btn_gauche = 0;
  }
  else if (isBitSet(PINC, BTN_GAUCHE) && old_btn_gauche == 0)
  {
    afficheBoutons(GAUCHE, false);
    old_btn_gauche = 1;
  }

  // Bouton DROITE
  if (!isBitSet(PINC, BTN_DROITE) && old_btn_droite == 1)
  {
    afficheBoutons(DROITE, true);
    old_btn_droite = 0;
  }
  else if (isBitSet(PINC, BTN_DROITE) && old_btn_droite == 0)
  {
    afficheBoutons(DROITE, false);
    old_btn_droite = 1;
  }

  // Bouton A - Active les LEDs vertes
  if (!isBitSet(PINC, BTN_A) && old_btn_a == 1)
  {
    afficheBoutons(A, true);
    analogWrite(DEL1VA, 255);
    analogWrite(DEL2VA, 255);
    analogWrite(DEL3VA, 255);
    old_btn_a = 0;
  }
  else if (isBitSet(PINC, BTN_A) && old_btn_a == 0)
  {
    afficheBoutons(A, false);
    analogWrite(DEL1VA, 0);
    analogWrite(DEL2VA, 0);
    analogWrite(DEL3VA, 0);
    old_btn_a = 1;
  }

  // Bouton B - Active les LEDs rouges
  if (!isBitSet(PINC, BTN_B) && old_btn_b == 1)
  {
    afficheBoutons(B, true);
    analogWrite(DEL1RA, 255);
    analogWrite(DEL2RA, 255);
    analogWrite(DEL3RA, 255);
    old_btn_b = 0;
  }
  else if (isBitSet(PINC, BTN_B) && old_btn_b == 0)
  {
    afficheBoutons(B, false);
    analogWrite(DEL1RA, 0);
    analogWrite(DEL2RA, 0);
    analogWrite(DEL3RA, 0);
    old_btn_b = 1;
  }

  // Bouton C - Active les LEDs bleues
  if (!isBitSet(PINC, BTN_C) && old_btn_c == 1)
  {
    afficheBoutons(C, true);
    analogWrite(DEL1BA, 255);
    analogWrite(DEL2BA, 255);
    analogWrite(DEL3BA, 255);
    old_btn_c = 0;
  }
  else if (isBitSet(PINC, BTN_C) && old_btn_c == 0)
  {
    afficheBoutons(C, false);
    analogWrite(DEL1BA, 0);
    analogWrite(DEL2BA, 0);
    analogWrite(DEL3BA, 0);
    old_btn_c = 1;
  }

  // Bouton encodeur - Réinitialise la valeur
  if (!isBitSet(PING, BTN_EN) && old_btn_encodeur == 1)
  {
    afficheBoutons(EN, true);
    old_btn_encodeur = 0;
    encoderVal = 0;
  }
  else if (isBitSet(PING, BTN_EN) && old_btn_encodeur == 0)
  {
    afficheBoutons(EN, false);
    old_btn_encodeur = 1;
  }
}

/**
 * Retourne l'état actuel des boutons
 * return Code du bouton appuyé ou -1 si aucun
 */
int lireBouton()
{
  if (isBitSet(PINC, BTN_HAUT) == 0)
    return HAUT;
  if (!isBitSet(PINC, BTN_BAS))
    return BAS;
  if (!isBitSet(PINC, BTN_GAUCHE))
    return GAUCHE;
  if (!isBitSet(PINC, BTN_DROITE))
    return DROITE;
  if (!isBitSet(PINC, BTN_A))
    return A;
  if (!isBitSet(PINC, BTN_B))
    return B;
  if (!isBitSet(PINC, BTN_C))
    return C;
  if (!isBitSet(PING, BTN_EN))
    return EN;
  return -1;
}

/*
 * Routine d'interruption pour l'encodeur rotatif
 * Incrémente ou décrémente selon la direction de rotation
 */
void encodeur()
{
  bool valB = isBitSet(PINE, ENC_B); // Lire l'état du channel B

  if (!valB)
  {
    encoderVal++;
  }
  else
  {
    encoderVal--;
  }
}

/*
 * Lit et affiche la valeur de la photocellule
 * Utilise un seuil de 5 pour éviter le scintillement
 */
void lirePhotocell()
{
  int sensorValue = analogRead(PHOTOCELL);
  static int oldSensorValue = 0;

  if (abs(sensorValue - oldSensorValue) >= 5) // Seuil anti-scintillement
  {
    int sensAns = sensorValue / 4;
    int oldsensAns = oldSensorValue / 4;

    // Efface l'ancienne valeur
    matrix.setCursor(0, 10);
    matrix.setTextColor(matrix.Color333(0, 0, 0));
    matrix.print(oldsensAns);

    // Affiche la nouvelle valeur
    matrix.setCursor(0, 10);
    matrix.setTextColor(matrix.Color333(0, 0, 7));
    matrix.print(sensAns);

    oldSensorValue = sensorValue;
  }
}

/**
 * Lit et affiche la valeur du potentiomètre
 * Utilise un seuil de 2 pour éviter le scintillement
 */
void lirePotentionmetre()
{
  int pmVal = analogRead(PM);
  static int oldpmVal = 0;

  if (abs(pmVal - oldpmVal) > 2) // Seuil anti-scintillement
  {
    int pmans = pmVal / 4;
    int oldpmans = oldpmVal / 4;

    // Efface l'ancienne valeur
    matrix.setCursor(0, 20);
    matrix.setTextColor(matrix.Color333(0, 0, 0));
    matrix.print(oldpmans);

    // Affiche la nouvelle valeur
    matrix.setCursor(0, 20);
    matrix.setTextColor(matrix.Color333(0, 0, 7));
    matrix.print(pmans);

    oldpmVal = pmVal;
  }
  else if (pmVal == 0)
  {
    matrix.setCursor(0, 20);
    matrix.setTextColor(matrix.Color333(0, 0, 7));
    matrix.print(0);
  }
}

/*
 * État DEBUT - Initialisation et séquence de démarrage
 * Affiche des formes colorées puis prépare l'interface de test
 */
void etatDebut()
{
  // Éteint les LEDs rouges
  analogWrite(DEL1RA, 0);
  analogWrite(DEL2RA, 0);
  analogWrite(DEL3RA, 0);

  // Remplit l'écran en bleu
  matrix.fillRect(0, 0, matrix.width(), matrix.height(), matrix.Color888(0, 0, 255));

  // Dessine un 'X' en rouge
  matrix.drawLine(0, 0, matrix.width() - 1, matrix.height() - 1, matrix.Color888(255, 0, 0));
  matrix.drawLine(matrix.width() - 1, 0, 0, matrix.height() - 1, matrix.Color888(255, 0, 0));
  delay(500);

  // Dessine un cercle en vert
  matrix.drawCircle(10, 10, 10, matrix.Color888(0, 255, 0));
  delay(500);

  // Dessine un cercle rempli en jaune
  matrix.fillCircle(40, 21, 10, matrix.Color888(255, 255, 0));
  delay(500);

  // Efface l'écran
  matrix.fillScreen(matrix.Color333(0, 0, 0));

  // Affiche tous les boutons
  afficheBoutons(HAUT, false, true);
  afficheBoutons(BAS, false, true);
  afficheBoutons(GAUCHE, false, true);
  afficheBoutons(DROITE, false, true);
  afficheBoutons(A, false, true);
  afficheBoutons(B, false, true);
  afficheBoutons(C, false, true);
  afficheBoutons(EN, false, true);

  // Affiche les valeurs initiales des capteurs
  afficherCapteur();

  // Passe à l'état TEST
  etatDuTest = TEST;
}

/*
 * État TEST - Mode de test continu des composants
 * Lit tous les boutons et capteurs et met à jour l'affichage
 * Combinaison EN + C déclenche l'animation
 */
void test1()
{
  lireBouton();
  lireBoutonsDebug();
  affiche_encodeur();
  lirePhotocell();
  lirePotentionmetre();

  // Vérifier si EN et C sont appuyés ensemble pour passer à l'animation
  if (!isBitSet(PING, BTN_EN) && !isBitSet(PINC, BTN_C))
  {
    etatDuTest = ANIMATION;
  }
}

/*
 * État ANIMATION - Affiche une séquence colorée
 * Bleu -> Vert -> Rouge puis retour au mode TEST
 */
void anim()
{
  // Animation bleue
  matrix.fillRect(0, 0, matrix.width(), matrix.height(), matrix.Color888(0, 0, 255));
  delay(500);

  // Animation verte
  matrix.fillRect(0, 0, matrix.width(), matrix.height(), matrix.Color888(0, 255, 0));
  delay(500);

  // Animation rouge
  matrix.fillRect(0, 0, matrix.width(), matrix.height(), matrix.Color888(255, 0, 0));
  delay(500);

  // Réinitialise l'affichage
  matrix.fillScreen(matrix.Color333(0, 0, 0));
  afficheBoutons(HAUT, false, true);
  afficheBoutons(BAS, false, true);
  afficheBoutons(GAUCHE, false, true);
  afficheBoutons(DROITE, false, true);
  afficheBoutons(A, false, true);
  afficheBoutons(B, false, true);
  afficheBoutons(C, false, true);
  afficheBoutons(EN, false, true);
  afficherCapteur();

  // Retour à l'état TEST
  etatDuTest = TEST;
}

// ============================================================================
// CONFIGURATION ET BOUCLE PRINCIPALE
// ============================================================================

void setup()
{
  Serial.begin(9600);

  // Initialisation de la matrice LED
  matrix.begin();
  matrix.fillScreen(matrix.Color333(0, 0, 0));
  matrix.setTextColor(matrix.Color333(7, 7, 7));
  matrix.setTextSize(1);

  // Configuration des ports I/O
  DDRG = setBitM(DDRG, B00000111);      // DEL1 RVB en sortie
  DDRL = setBitM(DDRL, B11111100);      // DEL2 et DEL3 RVB en sortie
  DDRC = clearBitM(DDRC, B11111110);    // Boutons en entrée
  PORTC = setBitM(PORTC, B11111110);    // Active pullups des boutons
  PORTG = setBitM(PORTG, B00100000);    // Configure bouton encodeur
  DDRE = setBitM(DDRE, B0010100);       // Configure broches encodeur
  DDRA = setBitM(DDRA, B10000000);      // Configure broche photocellule

  // Configuration des interruptions
  attachInterrupt(1, encodeur, RISING); // Interruption pour encodeur

  // Initialise l'état de départ
  etatDuTest = DEBUT;
}

void loop()
{
  switch (etatDuTest)
  {
  case DEBUT:
    etatDebut();
    break;

  case TEST:
    test1();
    Serial.println(encoderVal); // Envoie la valeur de l'encodeur au port série
    break;

  case ANIMATION:
    anim();
    break;
  }
}
#  Guide d'Utilisation MEDIPASS - Version Concise

**Système de Gestion Médicale Centralisée**  
*Version 1.0 *

---

##  Table des Matières

1. [Installation Rapide](#installation-rapide)
2. [Démarrage & Authentification](#démarrage--authentification)
3. [Guide Administrateur](#guide-administrateur)
4. [Guide Infirmier](#guide-infirmier)
5. [Guide Médecin](#guide-médecin)
6. [Gestion des ID](#gestion-des-id)
7. [Dépannage](#dépannage)

---

##  Installation Rapide
Ouvrir le fichier .cbp dans code block 

---

##  Démarrage & Authentification

### Écran Principal
```
Menu Principal
==============
1. Se connecter en tant qu'administrateur
2. Se connecter en tant que professionnel de santé
3. Quitter
```

### Identifiants par Défaut
| Rôle | Username | Password |
|------|----------|----------|
| Admin | `MediAdmin` | `admin123` |

### Première Connexion (Professionnel)
Après connexion, **changement obligatoire** du mot de passe :
```
Quel était l'ancien password ? [mot de passe temporaire]
Quel est le nouveau password ? [votre nouveau mot de passe]
```

---

##  Guide Administrateur

### Menu Admin
```
1. Créer un compte utilisateur
2. Supprimer un compte utilisateur
3. Modifier le rôle d'un utilisateur
4. Consulter un dossier médical
5. Voir les statistiques
6. Se déconnecter
```

### 1. Créer un Compte Utilisateur
```
Nom : Dupont
Prénom : Pierre
Email : pierre.dupont@hopital.fr
Téléphone : 06 12 34 56 78
Rôle (0=médecin, 1=infirmier) : 0

 Résultat :
ID généré : 174859665XXX
Username : DU.pierre1234
Password : [généré automatiquement]
```
** Noter les identifiants affichés**

### 2. Supprimer un Compte
```
ID de l'utilisateur : 174859665001
```

### 3. Modifier un Rôle
```
ID de l'utilisateur : 174859665001
Nouveau rôle : infirmier
```

### 4. Consulter un Dossier
```
ID du dossier : DOS001

 Nécessite autorisation préalable du médecin
Si autorisé : Affichage complet du dossier
Sinon : "Vous n'avez pas accès à ce dossier"
```

### 5. Statistiques Système
Affiche automatiquement :
- Nombre d'utilisateurs (médecins/infirmiers)
- Nombre de patients et dossiers
- Nombre de consultations

---

##  Guide Infirmier

### Menu Infirmier
```
1. Voir les disponibilités d'un médecin
2. Programmer une consultation
3. Créer un dossier médical patient
4. Voir les statistiques
5. Se déconnecter
```

### 1. Voir les Disponibilités
```
ID du médecin : 174859665001

Résultat : Planning complet avec créneaux disponibles/réservés
```

### 2. Programmer une Consultation

**Étape 1 : Sélection du médecin**
```
ID du médecin : 174859665001
```

**Étape 2 : Sélection du jour**
```
Jour (0=Lundi à 4=Vendredi) : 2
```

**Étape 3 : Sélection horaire**
```
Horaires Matin :        Horaires Après-midi :
0 = 08h00-08h30         8  = 14h00-14h30
1 = 08h30-09h00         9  = 14h30-15h00
2 = 09h00-09h30         10 = 15h00-15h30
3 = 09h30-10h00         11 = 15h30-16h00
4 = 10h00-10h30         12 = 16h00-16h30
5 = 10h30-11h00         13 = 16h30-17h00
6 = 11h00-11h30         14 = 17h00-17h30
7 = 11h30-12h00         15 = 17h30-18h00

Horaire : 5
```

**Étape 4 : Sélection patient**
```
ID du dossier patient : DOS001

 Consultation programmée !
ID consultation : CONS001
```

### 3. Créer un Dossier Patient

**Formulaire complet :**
```
1. Nom : Dupont
2. Prénom : Jean
3. Résidence : 123 Rue de la Paix, 75001 Paris
4. Profession : Ingénieur
5. Téléphone : 06 12 34 56 78
6. Courriel : jean.dupont@email.com
7. Situation Matrimoniale : Marié
8. Âge : 45
9. Taille (mètres) : 1.80
10. Poids (kg) : 75.5

 Dossier créé : DOS042
```

** Validation des entrées :**
- Âge : nombre entier positif
- Taille : nombre décimal (ex: 1.75)
- Poids : nombre décimal (ex: 70.5)

---

##  Guide Médecin

### Menu Médecin
```
1. Consulter un dossier médical
2. Ajouter des éléments au dossier
3. Supprimer des éléments du dossier
4. Voir les statistiques
5. Consulter votre planning
6. Supprimer un dossier médical
7. Se déconnecter
```

### 1. Consulter un Dossier
```
ID du dossier : DOS042

Affiche :
- Informations personnelles
- Antécédents médicaux
- Consultations
- Examens médicaux
- Prescriptions
```

### 2. Ajouter au Dossier

**Sous-menu :**
```
1. Ajouter un antécédent
2. Ajouter une consultation
3. Ajouter un examen médical
4. Ajouter une prescription
5. Retour
```

#### A. Ajouter un Antécédent
```
ID dossier : DOS042
Type : Diabète type 2
Description : Diabète diagnostiqué en 2015, traité par Metformine
```

#### B. Ajouter une Consultation
```
ID dossier : DOS042
Date (JJ-MM-AA) : 25-01-25
Heure (HH:MM:SS) : 14:30:00
Motif : Suivi diabète
Observations : TA 125/82, FC 72, Poids 75kg
Diagnostic : Diabète bien équilibré
```

#### C. Ajouter un Examen
```
ID dossier : DOS042
Type : Prise de sang
Résultat : Glucose 125 mg/dL, HbA1c 6.9%
```

#### D. Ajouter une Prescription
```
ID dossier : DOS042
Médicament : Metformine 850mg
Posologie : 1 comprimé x 2/jour
Date début (AAAA-MM-JJ) : 2025-01-15
Date fin (AAAA-MM-JJ) : 2025-07-15
```

### 3. Supprimer du Dossier

**Sous-menu identique avec suppression**
```
1. Supprimer un antécédent
2. Supprimer une consultation
3. Supprimer un examen médical
4. Supprimer une prescription
5. Retour

Exemple :
ID de l'antécédent : ANT003
Confirmation (oui/non) : oui
```

### 5. Consulter votre Planning
```
Affichage automatique du planning complet :
- Lundi à Vendredi
- 16 créneaux/jour (08h00-12h00, 14h00-18h00)
- Statut : Disponible / Réservé
```

### 6. Supprimer un Dossier
```
ID du dossier : DOS042

 OPÉRATION IRRÉVERSIBLE
Confirmation (oui/non) : oui

 Dossier supprimé
```

---

##  Gestion des ID

### Format des Identifiants

| Type | Format | Exemple | Génération |
|------|--------|---------|------------|
| **Utilisateur** | 174859665XXX | 174859665001 | Auto (compteur) |
| **Dossier** | DOSXXX | DOS001, DOS042 | Auto (compteur) |
| **Patient** | PATXXX | PAT001, PAT042 | Auto (lié au dossier) |
| **Consultation** | CONSXXX | CONS001, CONS127 | Auto (compteur) |
| **Antécédent** | ANTXXX | ANT001, ANT015 | Auto (compteur) |
| **Examen** | EXMXXX | EXM001, EXM020 | Auto (compteur) |
| **Prescription** | PRESXXX | PRES001, PRES042 | Auto (compteur) |
| **Créneau** | CRENXXX | CREN001, CREN080 | Auto (compteur) |
| **Planning** | PLANXXX | PLAN001, PLAN010 | Auto (1 par médecin) |

### Règles Importantes

1. **Les ID sont UNIQUES et AUTO-GÉNÉRÉS**
   - Ne jamais créer manuellement un ID
   - Toujours noter l'ID affiché après création

2. **Structure de compteur**
```
   XXX = numéro séquentiel (001, 002, ..., 999)
   - Moins de 10 : 00X (ex: DOS001)
   - Entre 10 et 99 : 0XX (ex: DOS042)
   - 100 et plus : XXX (ex: DOS128)
```

3. **ID Utilisateur spécial**
```
   Format : 174859665 + compteur à 3 chiffres
   Exemple : 174859665001, 174859665042
```

4. **Liaison ID Dossier-Patient**
```
   1 Dossier (DOS001) = 1 Patient (PAT001)
   Création simultanée, même numéro
```

### Récupération des ID

**Après création d'un compte :**
```
 Utilisateur créé
ID : 174859665005
Username : DU.pierre1737
Password : X#9k2@Lm
```

**Après création d'un dossier :**
```
 Dossier créé avec succès
ID Dossier : DOS042
ID Patient : PAT042
```

**Après ajout d'élément :**
```
 Consultation ajoutée
ID : CONS128

 Antécédent ajouté
ID : ANT015
```

### Vérification d'Existence

**Pour vérifier si un ID existe :**
1. Essayez d'accéder à l'élément
2. Si introuvable : message d'erreur
   - "Dossier médical inexistant"
   - "Utilisateur introuvable"
   - "Planning non trouvé"

---

## 🔧 Dépannage

### Erreurs Courantes

#### 1. Erreur de Saisie
```
Erreur: Veuillez entrer un chiffre, non une lettre

Solution : Entrer uniquement des nombres pour les choix de menu
```

#### 2. ID Invalide
```
Dossier médical inexistant

Solution : Vérifier le format exact de l'ID (DOS001, PAT042, etc.)
```

#### 3. Créneau Occupé
```
Échec de la réservation (créneau déjà occupé)

Solution : Choisir un autre horaire disponible
```

#### 4. Accès Refusé (Admin)
```
Vous n'avez pas accès à ce dossier

Solution : Le médecin doit d'abord autoriser l'accès
```

#### 5. Validation des Champs
```
Erreur : L'âge doit être un nombre entier
Erreur : La taille doit être un nombre décimal

Solution : Respecter les formats demandés
- Âge : 45 (entier)
- Taille : 1.75 (décimal avec point)
- Poids : 70.5 (décimal avec point)
```

### Conseils d'Utilisation

1. **Toujours noter les ID générés** immédiatement après création
2. **Vérifier les formats** avant de valider les saisies
3. **Utiliser des nombres** pour les choix de menu (1, 2, 3...)
4. **Confirmer les suppressions** - elles sont irréversibles
5. **Changer le mot de passe** dès la première connexion



---

##  Support

Pour toute question ou problème non résolu :
- Vérifier que tous les ID utilisés existent
- Respecter les formats de saisie indiqués
- Relancer l'application en cas de comportement inattendu

---

**Fin du Guide - Version 1.0**  
*Système MEDIPASS - POO Groupe 5*
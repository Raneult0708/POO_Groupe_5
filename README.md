# POO_Groupe_5

Étape 1 — Cloner le projet
git clone https://github.com/votreDepôt/POO_Groupe_5.git
cd POO_Groupe_5

 Étape 2 — Créer un dossier de build

Toujours dans le terminal :

mkdir build
cd build

 Étape 3 — Générer le projet Code::Blocks
🔹 Sous Windows (MinGW)
cmake -G "CodeBlocks - MinGW Makefiles" ..

🔹 Sous Linux
cmake -G "CodeBlocks - Unix Makefiles" ..

🔹 Sous macOS

(même commande que Linux)

cmake -G "CodeBlocks - Unix Makefiles" ..


 Ne pas oublier les deux points .. → ils disent à CMake d’aller lire le CMakeLists.txt dans le dossier parent.


 🔹 1) Installer CMake

Sans CMake → impossible de générer le projet Code::Blocks.

✔️ Sous Windows :

Télécharger : https://cmake.org/download/

Prendre Windows x64 Installer.

🔸 IMPORTANT → Cocher "Add CMake to PATH" pendant l'installation.

✔️ Sous Linux (Ubuntu / Debian) :
sudo apt install cmake

✔️ Sous macOS :
brew install cmake

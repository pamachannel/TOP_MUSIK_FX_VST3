#!/bin/bash
echo "======================================================"
echo "   TOP MUSIK FX - Installation simple macOS"
echo "   Reverse · Pause/Brake · Reverb (VST3 & AU)"
echo "======================================================"
echo ""
DIR="$( cd "$( dirname "${BASH_SOURCE[0]}" )" && pwd )"

if [ -d "$DIR/TOP MUSIK FX.vst3" ]; then
  echo "Installation du plugin VST3 dans /Library/Audio/Plug-Ins/VST3/ ..."
  sudo mkdir -p "/Library/Audio/Plug-Ins/VST3"
  sudo rm -rf "/Library/Audio/Plug-Ins/VST3/TOP MUSIK FX.vst3"
  sudo cp -R "$DIR/TOP MUSIK FX.vst3" "/Library/Audio/Plug-Ins/VST3/"
  sudo xattr -cr "/Library/Audio/Plug-Ins/VST3/TOP MUSIK FX.vst3"
fi

if [ -d "$DIR/TOP MUSIK FX.component" ]; then
  echo "Installation du plugin AU (Logic Pro) dans /Library/Audio/Plug-Ins/Components/ ..."
  sudo mkdir -p "/Library/Audio/Plug-Ins/Components"
  sudo rm -rf "/Library/Audio/Plug-Ins/Components/TOP MUSIK FX.component"
  sudo cp -R "$DIR/TOP MUSIK FX.component" "/Library/Audio/Plug-Ins/Components/"
  sudo xattr -cr "/Library/Audio/Plug-Ins/Components/TOP MUSIK FX.component"
fi

echo ""
echo "[SUCCES] Installation terminee !"
echo "Ouvrez Logic Pro, Cubase, Ableton Live ou FL Studio et relancez le scan des plugins."
read -p "Appuyez sur Entree pour fermer..."

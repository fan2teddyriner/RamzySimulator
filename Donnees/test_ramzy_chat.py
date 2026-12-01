"""Tests d'intégration du téléphone et de la mémoire (sans API)."""
from pathlib import Path
import subprocess, sys, tempfile, shutil
EXE=Path(sys.argv[1]).resolve() if len(sys.argv)>1 else Path('./guitest').resolve()
MODEL=Path(__file__).with_name('ramzy_ai_model.bin')

def call(messages, cwd):
    result=subprocess.run([str(EXE),'-77'],cwd=cwd,input='\n'.join(messages)+'\n',text=True,capture_output=True,check=True)
    out=result.stdout
    # Le testeur affiche les messages de l'utilisateur et la réponse du bot
    return out

with tempfile.TemporaryDirectory(prefix='ramzy_ai_test_') as root:
    root=Path(root)
    shutil.copy2(MODEL,root/'ramzy_ai_model.bin')
    out=call(['@cash 947321','@health 29','Quel est mon solde ?', 'Comment va ma santé ?', 'Mes projets ?', 'Et pourquoi ?', 'Est-ce que tu peux me dire la météo de demain ?'],root)
    assert '947 321 €' in out, out
    assert '29/100' in out, out
    assert 'aucune production' in out.lower(), out
    assert 'Je ne sais pas' in out, out
    print('[OK] Connexion aux statistiques de partie, suite de conversation, hors sujet')
    out=call(['Apprends: Quel est le code secret ? => Bleu', 'Quel est le code secret ?', 'Apprends: Quel est le code secret ? => Rouge', 'Quel est le code secret ?', 'Retiens que je préfère les drames'],root)
    assert 'IA: Bleu' in out, out
    assert 'IA: Rouge' in out, out
    print('[OK] Apprentissage, mise à jour de réponse, souvenir')
    out=call(['Quel est le code secret ?', 'Que sais-tu de moi ?'],root)
    assert 'IA: Rouge' in out and 'préfère les drames' in out, out
    print('[OK] Persistance de mémoire entre deux exécutions')
    out=call(['Salut, comment va ma famille et ma santé ?'],root)
    assert out.count('IA:') >= 2, out
    print('[OK] Deux demandes dans une conversation')
print('TOUS LES TESTS FONCTIONNELS PASSENT')

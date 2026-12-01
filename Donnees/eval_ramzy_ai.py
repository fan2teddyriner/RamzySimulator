"""Banc d'essai de généralisation RAMZY IA : formulations non présentes dans le corpus.
Usage: python3 eval_ramzy_ai.py ./guitest
"""
import collections, os, re, subprocess, sys
SAMPLES = {
0: ['Salut toi!', 'Bonjour monsieur le robot', 'Eh salut, ça roule ?', 'Bonsoir assistant', 'Coucou tu es disponible ?', 'Hey mon pote', 'Hello RAMZY', 'Bonjour, heureux de te voir'],
1: ['Tu es qui exactement ?', 'Quel est ton prénom à toi ?', 'Tu habites où?', 'Tu es une machine ?', 'Est-ce que tu es connecté au web ?', 'Explique moi ce que tu es', 'Avec quel langage tu as été programmé ?', 'Tu sais parler sans connexion ?'],
2: ['Peux-tu me dépanner ?', 'Je veux savoir comment t utiliser', 'Tu es capable de quoi ?', 'Quels sujets tu comprends ?', 'Comment enseigner quelque chose au bot ?', 'Donne le mode d emploi', 'Montre les fonctionnalités', 'On peut parler de quoi ensemble ?'],
3: ['Fais le point sur ma progression', 'Donne moi un résumé de ma carrière', 'Je suis à quel stade dans ce jeu ?', 'Mes indicateurs en ce moment ?', 'Quelles sont mes statistiques actuelles ?', 'Je réussis ma vie de star ?', 'Évalue ma situation générale', 'Comment se porte mon personnage ?'],
4: ['Tu peux vérifier mon solde ?', 'Il me reste combien sur mon compte personnel ?', 'J ai des dettes à régler ?', 'Il me faut de la thune', 'Est-ce que je suis riche ?', 'Parlons de ma trésorerie personnelle', 'Comment trouver du fric ?', 'Combien de liquidités me reste-t-il ?'],
5: ['La boîte de prod tourne bien ?', 'Combien reste dans les caisses du studio ?', 'Dois-je réduire les dépenses de la société ?', 'Ma société risque la faillite ?', 'Que faire avec mon entreprise de production ?', 'Quels sont les frais fixes du studio ?', 'État financier de ma boîte ?', 'Le compte professionnel est-il à découvert ?'],
6: ['Je suis au fond du trou', 'J ai perdu l envie de continuer ma carrière', 'Pourquoi suis-je si malheureux ?', 'Ma jauge de joie baisse', 'Je suis dégoûté de ma vie', 'Comment remonter mon bonheur ?', 'J ai le cafard', 'Tout me déprime ces derniers temps'],
7: ['Mon personnage ne tient plus debout', 'Il me faut du repos médical', 'J ai une blessure', 'Quelle est ma condition physique ?', 'Mon niveau de santé actuel ?', 'Peut-on aller à la clinique ?', 'Je suis malade et je dois me soigner', 'Est-ce que je risque l hospitalisation ?'],
8: ['Je voudrais voir mes enfants', 'Comment améliorer ma vie de famille ?', 'Je ne passe plus de temps avec les miens', 'Mon couple va mal', 'Ma relation avec ma femme', 'À combien est la jauge familiale ?', 'Mes proches me manquent', 'J aimerais passer une soirée en famille'],
9: ['As tu reçu de nouveaux contrats ?', 'Un réalisateur souhaite me recruter ?', 'Trouve le meilleur cachet proposé', 'Y a-t-il des castings en attente ?', 'Quelles opportunités pour tourner ?', 'Je dois choisir quelle proposition ?', 'A-t-on offert un rôle au personnage ?', 'Le prochain travail disponible ?'],
10: ['Où en est la production en cours ?', 'Mon long métrage est presque fini ?', 'Quels films dois-je terminer ?', 'Quelle est la phase de tournage ?', 'Comment progresse la postproduction ?', 'Mes projets actifs ?', 'Est-ce que mon film va bientôt sortir ?', 'Je veux lancer une nouvelle réalisation'],
11: ['Quelles activités pour cette semaine ?', 'Je peux encore faire quelque chose dans mon planning ?', 'Ai-je assez de capacité ?', 'Je travaille trop actuellement ?', 'Tu peux organiser ma journée ?', 'Combien de créneaux disponibles ?', 'Je veux augmenter mes compétences avec des cours', 'Que dois-je mettre dans mon emploi du temps ?'],
12: ['Combien rapportent les droits de mes œuvres ?', 'Les revenus de diffusion arrivent quand ?', 'Quel est le montant des royalties ?', 'Est-ce que mes anciens films me paient encore ?', 'Quel argent me rapportent les rediffusions ?', 'Mes recettes automatiques ?', 'À partir de quand les films versent des droits ?', 'Combien de redevances touché-je ?'],
13: ['Comment entrer à l Élysée ?', 'Je veux gagner la présidentielle', 'Peux-tu m aider pour mon programme électoral ?', 'Mes intentions de vote ?', 'J ai besoin des signatures pour être candidat', 'Comment convaincre les électeurs ?', 'Quelles chances de remporter le scrutin ?', 'Lance une campagne de politique'],
14: ['Une pandémie s est déclarée ?', 'Comment avance la recherche médicale ?', 'Les infectés envahissent la ville', 'Où en est la contamination ?', 'Le laboratoire fabrique-t-il un vaccin ?', 'Parle des zombies et du virus', 'Que faire contre l épidémie ?', 'Les expériences sur le pathogène'],
15: ['Quelles actions privilégier ?', 'Décide d une stratégie à ma place', 'Propose une prochaine étape', 'Je suis perdu dans le jeu, que choisir ?', 'Tu ferais quoi dans cette situation ?', 'Quel devrait être mon prochain mouvement ?', 'J ai besoin de recommandations', 'Quelle serait la meilleure décision ?'],
16: ['Je te remercie mille fois', 'Ça me rend service merci', 'C était utile bravo', 'Tu m as sauvé, merci', 'Je t en suis reconnaissant', 'Merci pour ta réponse', 'Sympa de ta part !', 'Un grand merci à toi'],
17: ['Sors-moi une histoire drôle', 'Je veux entendre une vanne', 'Peux-tu me faire rigoler ?', 'Un peu d humour stp', 'Fais une plaisanterie', 'J ai besoin de rire', 'Tu connais des blagues ?', 'Un bon mot pour détendre l ambiance'],
18: ['À demain assistant', 'Je dois te quitter', 'Bonne soirée au revoir', 'À la prochaine RAMZY', 'Bye bye collègue', 'Allez ciao', 'Je ferme le téléphone', 'À tout à l heure'],
19: ['Tu peux préciser ?', 'Donne davantage de détails', 'Comment ça se fait ?', 'Explique ce raisonnement', 'J ai pas compris, continue', 'Mais à cause de quoi ?', 'Dis-m en davantage', 'Et qu est ce qui arrive ensuite ?'],
20: ['Comment tourner une scène de combat ?', 'Comment produire un court ?', 'Je rêve de devenir cinéaste', 'Parlons des techniques de réalisation', 'Comment obtenir une bonne performance d acteur ?', 'Quelles étapes avant le tournage ?', 'Comment faire du cinéma sans budget ?', 'Différence entre producteur et réalisateur ?'],
21: ['Je cherche une intrigue originale', 'Que doit contenir un script ?', 'Mon dialogue paraît artificiel', 'Aide-moi à inventer une histoire', 'Il me faut une bonne fin pour le scénario', 'Comment imaginer un protagoniste ?', 'Comment améliorer mon deuxième acte ?', 'Écrire une scène intense'],
22: ['Peux-tu m expliquer ce que fait un CPU ?', 'Comment faire mon premier programme ?', 'Je voudrais créer un logiciel', 'Je veux apprendre à coder', 'C est quoi le machine learning ?', 'Explique moi une variable informatique', 'Quel langage de programmation utiliser ?', 'Comment fonctionne le système d exploitation ?'],
23: ['En quelle année Napoléon a-t-il été sacré ?', 'Quelle est la capitale du Portugal ?', 'Pourquoi le ciel est-il bleu ?', 'Qui a écrit les Misérables ?', 'Quelle est la vitesse de la lumière ?', 'Qui a découvert la pénicilline ?', 'Parle de littérature française', 'Comment expliquer les trous noirs ?'],
24: ['Je suis terrifié', 'J angoisse pour demain', 'Mes nerfs vont lâcher', 'Je ressens trop de pression', 'Je suis complètement stressé', 'J ai une crise de panique', 'J ai besoin de me calmer', 'Ça me fait vraiment peur'],
25: ['Rappelle-moi ce que je t ai confié', 'Quels faits as-tu enregistrés sur moi ?', 'Tu as retenu mes préférences ?', 'Qu est ce que tu sais à mon sujet ?', 'Quels souvenirs me concernant ?', 'Peux-tu me rappeler notre conversation ?', 'As tu sauvegardé des informations ?', 'Récapitule les choses dont tu te souviens'],
26: ['Quel temps fera-t-il à Lisbonne demain ?', 'Peux-tu me réserver un billet de train ?', 'Combien coûte une maison au Maroc ?', 'La casserole est sur le balcon', 'Ma bicyclette a sept pieds', 'xylophone quantique turquoise', 'Peux-tu me donner le cours du bitcoin en direct ?', 'Je veux acheter une paire de chaussures', 'Un éléphant rose sur Jupiter', 'Mon perroquet connaît les maths', 'Trouve ma position GPS actuelle', 'Tu peux te connecter à mon compte bancaire ?', 'Combien y a t il de planètes ?', 'Je n aime pas les asperges', 'Les nuages ont des chemises', 'Rends moi invisible', 'Quel est le numéro de mon voisin ?', 'Montre moi les actualités du jour', 'Peux-tu envoyer un email ?', 'C est quoi la recette du couscous ?', 'La météo à Paris ?', 'Combien font trente sept fois vingt quatre ?', 'Le chocolat fait-il grossir ?', 'Quel est le sens de la vie ?', 'Je veux changer le mot de passe wifi', 'Mon chat miaule', 'Comment démonter une armoire ?', 'Combien de temps pour cuire le riz ?', 'Quel est le cours de la bourse ?', 'Je vais au supermarché'],
}

def evaluate(exe):
    items=[(label, q) for label, qs in SAMPLES.items() for q in qs]
    stdin='\n'.join(q for _,q in items)+'\n'
    cp=subprocess.run([exe,'-79'], input=stdin, text=True, capture_output=True, check=True)
    lines=[l for l in cp.stdout.splitlines() if re.match(r'^\s*\d+\s',l)]
    assert len(lines)==len(items), (len(lines),len(items), cp.stderr)
    stats=collections.Counter(); errors=[]
    for (expect,q),line in zip(items, lines):
        predict=int(line.split()[0]);
        stats[(expect, predict)]+=1
        if expect!=predict: errors.append((expect,predict,q,line))
    yes=len(items)-len(errors)
    print('Exact classifieur:', yes, '/', len(items),f'({100*yes/len(items):.1f}%)')
    print('Par classe:', ' '.join(f'{label}:{sum(stats[(label,label)] for _ in [0])}/{len(qs)}' for label,qs in SAMPLES.items()))
    print('Erreurs:',len(errors))
    for e,p,q,line in errors: print(f'  attendu={e:2} recu={p:2} {q}')
    return yes,len(items),errors

if __name__=='__main__':
    evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')

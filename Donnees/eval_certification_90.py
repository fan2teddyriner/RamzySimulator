"""Évaluation finale, écrite après gel du classifieur et avant toute exécution.
Ces énoncés ne figurent pas dans le corpus et ne sont pas inclus dans les repères.
Les corrections de modèle à partir de ce résultat invalideraient ce statut.
"""
import sys
import eval_ramzy_ai as base
S={
0: '''Bien le bonsoir l'ami !|Salut, t'es en ligne ?|Hello le robot, heureux de te voir|Eh coucou, me revoilà|Hé toi, bonjour !''',
1: '''C'est une intelligence artificielle qui me répond ?|Tu parles sans aucune aide humaine ?|As-tu vraiment une âme ?|Ton programme tourne-t-il sur mon PC ?|D'où vient ton intelligence de chatbot ?''',
2: '''Quelles fonctions as-tu à ma disposition ?|Explique comment débuter une conversation utile|Quels problèmes peux-tu résoudre dans cette partie ?|Je voudrais connaître ton mode d'utilisation|Aide-moi à découvrir les options de l'assistant''',
3: '''Peux-tu dresser un bilan de ma réussite globale ?|Mon évolution de carrière est-elle positive ?|Quel portrait de ma progression dans le simulateur ?|Résume les étapes de mon parcours de star|Je veux tous mes indicateurs du personnage''',
4: '''J'ai combien de liquidités de côté ?|Ma trésorerie personnelle tient-elle le coup ?|Je n'ai plus assez d'argent pour les dépenses|Quel montant reste sur mon compte de joueur ?|Je risque un découvert bancaire personnel ?''',
5: '''Est-ce que mon studio est en déficit ?|Peux-tu analyser la situation des comptes de l'entreprise ?|La société de cinéma a-t-elle assez de trésorerie ?|Quelles charges dois-je payer dans ma boîte de production ?|Mon activité de producteur génère-t-elle du bénéfice ?''',
6: '''Ma jauge de bonheur est au plus bas|Je me sens déprimé depuis quelque temps|Pourquoi mon personnage a-t-il perdu sa joie ?|Je suis triste et n'ai plus de motivation|Aide-moi à retrouver un bon état d'esprit''',
7: '''Mon état physique m'inquiète|Combien affiche la barre de santé ?|Je suis souffrant et je devrais me soigner|Ma forme est trop faible pour travailler|Je veux connaître mon risque d'hospitalisation''',
8: '''Je souhaiterais passer la journée avec mes enfants|Est-ce que l'harmonie de mon couple se dégrade ?|Mes rapports avec mes proches sont devenus froids|Je ne m'occupe plus de ma famille|Comment améliorer mon lien avec mon épouse ?''',
9: '''Les directeurs de casting m'ont-ils contacté ?|Quels rôles de cinéma sont encore disponibles ?|J'ai reçu des propositions de tournage ?|Quel cachet m'offrira le prochain contrat ?|Mon agent artistique a-t-il trouvé du travail ?''',
10: '''Où en est la réalisation de la série télé ?|Mon projet de long métrage est-il toujours en cours ?|Combien d'avancement pour le film actuellement produit ?|Le tournage est-il proche de son terme ?|Puis-je achever bientôt la production en cours ?''',
11: '''Je souhaite planifier mon emploi du temps|Quelle activité puis-je placer cette semaine ?|Ai-je encore des points d'action utilisables ?|Ma charge hebdomadaire est-elle trop lourde ?|Quand puis-je ajouter une séance de formation ?''',
12: '''Les royalties de mon cinéma me rapportent combien ?|Je veux comprendre mes revenus de rediffusion|Quelles sommes viennent des droits d'auteur ?|Mes films anciens gagnent-ils encore de l'argent ?|Que rapporte la diffusion de mes anciennes productions ?''',
13: '''Je prépare ma campagne pour devenir président|Quelle est mon intention de vote selon les sondages ?|Les électeurs sont-ils convaincus par mon programme ?|Je dois obtenir assez de signatures électorales|Ai-je une chance de remporter le prochain scrutin ?''',
14: '''Y a-t-il une épidémie dans le monde du jeu ?|Mon laboratoire a-t-il conçu le vaccin contre l'infection ?|Est-ce que les malades contaminés se multiplient ?|Le virus progresse-t-il en dehors de la ville ?|Quel est le résultat des recherches sur les zombies ?''',
15: '''Quel est ton meilleur conseil pour la prochaine action ?|Si tu jouais à ma place, tu choisirais quoi ?|Je voudrais une stratégie pour progresser plus vite|Quelle priorité faudrait-il adopter dans cette partie ?|Conseille-moi une décision efficace pour le joueur''',
16: '''C'est super gentil, merci !|Bien joué, tu m'as vraiment servi|Je te remercie pour ta patience|Ton aide est très appréciée|Parfait, je te suis reconnaissant !''',
17: '''Tu peux me raconter une devinette drôle ?|J'ai envie de rire d'une histoire de cinéma|Balance une blague amusante|Une petite plaisanterie pour égayer ma journée ?|Tu connais un jeu de mots comique ?''',
18: '''Je dois y aller, bonne nuit !|Merci, on parlera demain|Bye bye et à bientôt|On se quitte ici, à la prochaine|Je ferme le chat, au revoir !''',
19: '''Peux-tu développer un peu ta réponse ?|C'est-à-dire, tu peux préciser ?|Explique pourquoi tu arrives à cette conclusion|Je voudrais davantage d'explications|Donne les détails derrière ce que tu affirmes''',
20: '''Comment réussir un tournage à petit budget ?|J'apprends le métier de réalisateur|Peux-tu expliquer les techniques de mise en scène ?|Je voudrais comprendre comment diriger des acteurs|Quel est le rôle de la caméra sur un plateau ?''',
21: '''Comment écrire des dialogues qui sonnent vrais ?|Mon scénario n'a pas assez de tension|Je cherche à créer une intrigue surprenante|Je voudrais développer le caractère du protagoniste|Quelle structure donner à mon récit dramatique ?''',
22: '''Je débute en programmation informatique|Un processus Windows fonctionne comment ?|Comment coder une boucle en Python ?|Je veux concevoir un algorithme de tri|C'est quoi la mémoire vive d'un ordinateur ?''',
23: '''Quel roi régnait pendant la guerre de Cent Ans ?|Qu'est-ce qui explique les éclipses de Soleil ?|Parle-moi de la littérature du dix-neuvième siècle|Pourquoi les planètes ne tombent-elles pas ?|Qui est l'auteur des Fleurs du mal ?''',
24: '''Je ressens une montée d'anxiété|J'ai peur et mon cœur s'emballe|Le stress me rend incapable de réfléchir|Que faire pour calmer cette panique ?|Je suis tendu et terriblement inquiet''',
25: '''Tu as mémorisé quels renseignements sur moi ?|Peux-tu te rappeler nos échanges précédents ?|Dis-moi les choses que je t'ai confiées hier|Quels souvenirs as-tu conservés de moi ?|Quelles données personnelles le bot connaît-il ?''',
26: '''Peux-tu consulter les prévisions météo du week-end ?|Je voudrais payer ma facture de téléphone|Est-ce que ma ville a un réseau de métro ?|Le chat a dormi toute la matinée|Comment cuire des œufs brouillés ?|Je dois choisir un nouveau forfait mobile|Réserve-moi une table au restaurant|Est-il possible d'acheter des médicaments en ligne ?|Mon pneu de voiture est crevé|Combien coûterait un vol vers Montréal ?|Peux-tu me montrer une photo de la Tour Eiffel ?|Envoie une notification à ma sœur|L'ascenseur est tombé en panne|Je cherche des chaussures de course|Quel est le taux euro-dollar aujourd'hui ?|Je voudrais connaître l'heure à Séoul|Le paquet postal est arrivé hier|Où se trouve le cinéma le plus proche ?|Peux-tu allumer les lampes du salon ?|Quelle station de radio diffuse du jazz ?|Comment changer les draps de mon lit ?|Mon vélo a perdu sa chaîne|Le bus pour Paris part à midi|Aide-moi à traduire cette phrase en allemand|Mon chien ne mange pas ses croquettes|Pourrais-tu ouvrir un compte bancaire pour moi ?|Les baskets sont trop petites|Peux-tu trouver un hôtel pas cher ?|Que faire si ma chaudière ne démarre plus ?|Peux-tu calculer la TVA de cette facture ?''',
}
base.SAMPLES={k:[x.strip() for x in v.split('|')] for k,v in S.items()}
if __name__ == '__main__':
 base.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')

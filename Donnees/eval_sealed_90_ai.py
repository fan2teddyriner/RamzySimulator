"""Banc de verification externe REDIGE AVANT le nouvel entrainement.
Ne pas reutiliser ces textes pour les reperes/corpus. Une seule mesure finale.
Exactitude de l'INTENTION, pas des reponses libres.
"""
import eval_ramzy_ai as ref
ref.SAMPLES = {
0: ['Hey salut salut !','Enchanté de te revoir','Bonne après-midi l ami','Salut, on discute ?'],
1: ['Tu es un être vivant ou un logiciel ?', 'Es-tu doté de sentiments véritables ?', 'Qui a conçu ton système de dialogue ?', 'Est ce une intelligence autonome ?'],
2: ['Pour commencer, quels outils proposes tu ?', 'Dans quel domaine peux tu être utile ?', 'Explique ce que je peux demander ici', 'Comment interagir avec cet assistant ?'],
3: ['J aimerais un portrait global de mon avancement', 'Qu ai je accompli dans cette partie jusqu ici ?', 'Évalue mon évolution depuis le premier jour', 'Donne un état général de mon personnage'],
4: ['Mes fonds personnels suffiront ils ?', 'Vérifie mon portefeuille dans le jeu','Mon budget privé se porte comment ?', 'Combien puis je dépenser sans emprunter ?'],
5: ['Peux tu analyser le bilan de la société de production ?', 'Notre entreprise est-elle proche de la faillite ?', 'Combien restent dans les comptes professionnels ?', 'Les charges de mon studio sont elles lourdes ?'],
6: ['Je ne ressens plus de plaisir en jouant mon personnage', 'Mon personnage perd le goût de vivre', 'La jauge d humeur baisse continuellement', 'Comment retrouver une attitude positive ?'],
7: ['J ai de la fièvre dans la simulation', 'Ma forme corporelle ne cesse de baisser', 'Je dois prendre soin de ma condition physique', 'Quelles conséquences si mon avatar tombe malade ?'],
8: ['Je néglige la relation avec mes enfants', 'Faut-il améliorer mon entente conjugale ?', 'Je voudrais passer une soirée avec ma famille', 'Comment s occuper davantage de mon partenaire ?'],
9: ['A-t-on reçu des sollicitations pour un rôle ?', 'Le prochain casting sera-t-il rémunérateur ?', 'Quel contrat de comédien pourrais-je signer ?', 'Une offre d emploi dans le cinéma m attend ?'],
10: ['Est-ce que nos productions sont proches de la sortie ?', 'L évolution du long métrage est-elle satisfaisante ?', 'Quel est le statut du montage de ma série ?', 'Quand achèverons nous la production en cours ?'],
11: ['Comment répartir les heures disponibles cette semaine ?', 'Ai je encore du temps pour une activité ?', 'Quelles formations puis je planifier ?', 'Mon programme hebdomadaire est trop chargé ?'],
12: ['Mes films diffusés autrefois rapportent-ils encore ?', 'Quand seront payés les droits audiovisuels ?', 'Les redevances de diffusion suffisent-elles ?', 'L exploitation du catalogue me verse quoi ?'],
13: ['Mon score auprès des votants est il bon ?', 'Quel résultat attendre des prochaines urnes ?', 'Dois je organiser un rassemblement électoral ?', 'Combien de soutiens pour ma candidature ?'],
14: ['Le virus de mon laboratoire est-il maîtrisé ?', 'L épidémie du jeu progresse-t-elle ?', 'Existe-t-il un remède aux personnes contaminées ?', 'Les cas d infection augmentent dans ma ville virtuelle ?'],
15: ['À ta place, je prioriserais quelle action ?', 'Je voudrais un plan efficace pour ma partie', 'Quelle décision aura le meilleur impact ?', 'J hésite sur ce que je dois entreprendre ensuite'],
16: ['Ta réponse était excellente, bravo', 'Je suis reconnaissant de ton aide', 'Super, ça répond à ma question !', 'Merci bien, c était vraiment utile'],
17: ['Raconte quelque chose d amusant pour me distraire', 'Une devinette drôle s il te plaît', 'J ai besoin de rigoler un instant', 'Sors une plaisanterie sur les caméras'],
18: ['Je te dis à une autre fois', 'Je vais fermer cette discussion maintenant', 'Au plaisir de revenir parler', 'À plus tard, porte toi bien'],
19: ['Je voudrais une explication plus précise', 'Peux-tu dire la même chose autrement ?', 'Quelles en sont les causes ?', 'Explique davantage ce point précis'],
20: ['Peux tu m enseigner la mise en scène ?', 'Comment obtenir un bon cadrage à la caméra ?', 'Quelles responsabilités pour le chef opérateur ?', 'Je prépare mon tout premier tournage'],
21: ['L écriture de mes personnages manque de profondeur', 'Améliore le rebondissement de mon deuxième acte', 'Comment construire des scènes crédibles ?', 'Je veux rendre mes dialogues naturels'],
22: ['Je voudrais connaître le fonctionnement d une base SQL', 'Comment déboguer un algorithme ?', 'Par où commencer pour développer un programme ?', 'À quoi sert un compilateur C ?'],
23: ['Pourquoi existe-t-il des saisons ?', 'Qui gouvernait la France sous Louis XIV ?', 'Quelle est la plus grande planète du système solaire ?', 'D où viennent les comètes ?'],
24: ['Je suis assailli par une inquiétude incontrôlable', 'Cette situation m effraie énormément', 'Je ressens une tension nerveuse intense', 'Apprends moi à me calmer quand je panique'],
25: ['Qu est ce qui figure dans ta mémoire au sujet de moi ?', 'Raconte ce que tu as mémorisé de mon profil', 'Te rappelles-tu mes préférences passées ?', 'Peux tu retrouver nos échanges antérieurs ?'],
26: ['Répare ma machine à laver', 'Quelle météo à Lisbonne ?', 'Faut-il acheter une assurance automobile ?', 'Mon téléphone ne charge plus', 'Traduis ce poème en grec', 'Commande des frites', 'Le carrelage de mon salon est bleu', 'Puis je échanger des livres à la médiathèque ?', 'Aide moi à réserver un vol', 'Combien de dollars vaut un yen ?', 'Peux tu consulter mon compte de paiement ?', 'Quel bus va à la gare ?', 'Je veux une recette de muffins', 'Mon chien s est échappé', 'Change mon mot de passe', 'La pluie traverse la toiture', 'Quel jour tombe Noël cette année ?', 'Je vais prendre un bain chaud', 'Existe-t-il une promo pour une télévision ?', 'Quelle équipe a gagné hier ?'],
}
if __name__ == '__main__':
 import sys
 ref.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')

# Project Jade (G19-w): Quest plan 2's texts. Edit here, then run `python3 jade/tools/plan2_texts.py` to rewrite
# data/scripts/jade_plan2_text.inc. '|' starts a new box; lines wrap at 34 characters (placeholders counted by WEIGHT).
import re
T = {}
def t(name, text): T[name] = text
PK = 'POKéMON'
# --- Field notes
t('AideOffer', "Oh, you've got your own POKéDEX now!|The PROFESSOR asked me to fill his notebook with what lives on the routes nearby.|But he keeps sending me out on errands…|Could you see a few kinds for me? Six different POKéMON on ROUTES 101, 102 and 103.|Just seeing them is enough. Your POKéDEX keeps track!")
t('AideProgress', "Let's see… {STR_VAR_1} of the {STR_VAR_2} I need so far.|Keep at it!")
t('AideThanks', "That's all of them! The notebook's coming along nicely.|Please take these for your trouble.")
t('AideNotebookFull', "The SAFARI ZONE pages are done! The PROFESSOR's notebook is finally full.|These were for a real field researcher. That's you!")
t('FieldNotes2Call', "… … … … … …\n… … … … … Beep!|BIRCH's AIDE: {PLAYER}? It's me, from the lab!|The PROFESSOR's notebook needs the POKéMON of the desert on ROUTE 111 and the ash grass on ROUTE 113.|Four kinds would do. Tell me when you've seen them!|… … … … … …\n… … … … … Click!")
t('FieldNotes3Call', "… … … … … …\n… … … … … Beep!|BIRCH's AIDE: {PLAYER}, one last favour!|The notebook's final pages are for the SAFARI ZONE near LILYCOVE.|Five kinds there, and the notebook is done!|… … … … … …\n… … … … … Click!")
# --- Spores
t('MycologistOffer', "Shh! The spores are settling…|I'm studying the mushrooms of PETALBURG WOODS. I'm missing three TINY MUSHROOMS from along this west path.|And I've never seen a SHROOMISH up close. Its cap is where the spores come from!|Bring me three TINY MUSHROOMS and show me a SHROOMISH, would you?")
t('MycologistWhere', "The TINY MUSHROOMS hide in the grass on this side of the woods: one up north, one by the middle, one down south.|Look closely. They're tiny!")
t('MycologistShroomish', "You found the mushrooms! Now, a SHROOMISH… They live in these woods. Bring one along!")
t('MycologistThanks', "Three TINY MUSHROOMS and a SHROOMISH! Look at those spores…|Here. A BIG MUSHROOM for your three small ones, and some berries to keep you awake.")
t('MycologistHollow', "By the way… east of here the trees grow strangely. Someone cut a path behind two small trees.|I heard a big bug POKéMON guards a hollow back there. Be careful with an axe around it.")
t('MushroomFound', "There's a TINY MUSHROOM in the grass!")
# --- Homework
t('PageBlows', "A gust of wind!|A sheet of paper blew against {PLAYER}'s feet.|“RUSTBORO POKéMON SCHOOL… homework, page 1.”|Someone must be missing the rest of it…")
t('CutterPage', "Hm? This paper flew in through the window this morning.|“Homework, page 2”? Not mine! Take it, if you know whose it is.|{PLAYER} got the page!")
t('PageWingull', "The WINGULL has a sheet of paper in its beak!")
t('PageDropped', "The WINGULL dropped the paper!|“Homework, page 3.”|{PLAYER} got the page!")
t('StudentLost', "The wind took my homework! All three pages!|RUSTBORO's wind is the worst…")
t('StudentThanks', "My homework! All three pages, and only a little nibbled!|Thank you! Here, take these. I got them for perfect attendance.")
t('StudentDone', "I got a gold star! I keep my homework in a bag now.")
# --- Which way
t('WurmpleArgument', "BOY: My WURMPLE's going to be a BEAUTIFLY! Everyone knows that!|OTHER BOY: No way! It'll be a DUSTOX! Mine did!|BOY: Hey, you! You look like you know about POKéMON.|Show us a BEAUTIFLY or a DUSTOX, and we'll see who's right!")
t('KidsArguing', "BEAUTIFLY! DUSTOX! BEAUTIFLY!")
t('KidsWaiting', "Show us a BEAUTIFLY or a DUSTOX! Then we'll know!")
t('KidsSeeBeautifly', "Whoa, a BEAUTIFLY! Look at those wings!")
t('KidsSeeDustox', "Whoa, a DUSTOX! Look at that dust!")
t('KidsFirst', "So a WURMPLE really turns into that…|Here, take this SILVER POWDER. It's the scales we saved from our bug catching.|If you show us the other one too, we'll give you our honey!")
t('KidsBoth', "Both of them! So a WURMPLE can grow either way!|I guess we were both right… Here, our honey. We were saving it for bait.")
t('KidsDone', "We're raising one each now. Mine will be a BEAUTIFLY, and his a DUSTOX!")
# --- Sableye
t('Glint0', "Something glints in the rock… It's a gem!")
t('GlintSnatched', "A SABLEYE leapt out of the dark and snatched it!|It scurried off, deeper into the cave…")
t('GlintPebble', "Something glints… Just a shiny pebble the SABLEYE dropped.|Another glint further on!")
t('GlintLast', "The last glint… The SABLEYE is right there, clutching its gem!")
t('SableyeClutches', "The SABLEYE hisses and hugs the gem!")
t('SableyeDropped', "The SABLEYE dropped the gem in the fight!")
t('CollectorTalk', "I collect gems. The finest come from GRANITE CAVE…|But the SABLEYE there eat them! Or hide them, nobody knows.")
t('CollectorStory', "A SABLEYE's trail of gems? Ha!|They hoard gems in dens far below and guard them with their lives.|You got one of its gems back! That deserves a prize from my collection.")
t('CollectorDone', "A SABLEYE's eyes are gems too, you know. Don't stare too long…")
# --- Musician
t('MusicianOffer', "Listen… The tunnel sings back whatever you tell it!|I'm making a song from its echoes. I need three voices: a WHISMUR's whisper, a WINGULL's call and a ZUBAT's screech.|Could you bring all three?")
t('MusicianMissing', "The song still needs a WHISMUR, a WINGULL and a ZUBAT. All three together, please!")
t('MusicianRecord', "Perfect! One, two, three… sing!|The tunnel echoes back the three voices as one song!")
t('MusicianThanks', "That's it! That's the tunnel's song!|Here, for the band. You're part of it now.")
t('MusicianDone', "I play the tunnel's song every evening. The diggers hum along!")
# --- Fan mail
t('GreeterOffer', "That's MR. STONE's LETTER for STEVEN, isn't it?|Um… could my letter go along with it? It's just a little fan letter…|STEVEN's amazing! Please, give it to him with the LETTER!")
t('GreeterNotYet', "Did you give STEVEN my letter yet? He's in GRANITE CAVE, by DEWFORD.")
t('GreeterThanks', "He got it? Really? Did he smile?|Thank you! Please take these. I won them in a DEVON raffle!")
t('GreeterPicture', "{PLAYER}! STEVEN came by the office!|He signed a picture for me… and he left these for the one who brought my letter!")
t('FanMail2Call', "… … … … … …\n… … … … … Beep!|DEVON RECEPTIONIST: {PLAYER}? You won't believe it!|STEVEN came to DEVON! He read my letter!|He left something for you at the desk. Come by RUSTBORO!|… … … … … …\n… … … … … Click!")
# --- Rydel
t('RydelOffer', "Hey, how's the bike? Good! Then it's time for a test ride!|Three parcels need delivering: to the DAY-CARE on ROUTE 117, VERDANTURF's MART, and the decoration stall at SLATEPORT's market.|Deliver all three within 600 steps! Go, go, go!")
t('RydelAgain', "Too slow last time! Let's try again. Same three parcels, 600 steps!")
t('RydelHurry', "What are you doing here? Pedal, pedal, pedal!")
t('RydelPaid', "All delivered in time! That's what a RYDEL bike can do!|Here's your pay.")
t('Got3000', "{PLAYER} received ¥3000!")
t('Got6000', "{PLAYER} received ¥6000!")
t('RydelFortreeParcel', "Here's the parcel for FORTREE's MART!|From the moment you leave, 900 steps! Go!")
t('Rydel2Call', "… … … … … …\n… … … … … Beep!|RYDEL: {PLAYER}! It's RYDEL, from the bike shop!|I've got a rush parcel for FORTREE, and you're the fastest rider I know.|Come pick it up in MAUVILLE!|… … … … … …\n… … … … … Click!")
t('ParcelDelivered', "A parcel from RYDEL? Right on time!|Thanks!")
# --- Ribbon
t('ShyGirlOffer', "Oh! Um… hello.|I want to enter a POKéMON CONTEST one day. In LILYCOVE, where the big hall is.|But my SKITTY and I… we're not close enough yet, I think.|Could you show me a POKéMON that truly loves its trainer? I want to see how it looks at you.")
t('ShyGirlHint', "A POKéMON that adores you… The man in the house by the tunnel can tell you how much yours like you.")
t('ShyGirlSees', "Oh… look how {STR_VAR_1} looks at you!|That's what I want with my SKITTY. Thank you!|Please take these. And this poster… I drew it for my room, but you should have it.")
t('ShyGirlDreams', "I'll go to LILYCOVE one day. My SKITTY and I are practising every day!")
t('ShyGirlContestDay', "{PLAYER}! You came!|I made it to LILYCOVE… My first contest is today! Will you watch?")
t('ShyGirlContest', "She walks onto the stage with her SKITTY…|The crowd goes quiet. Her SKITTY looks only at her, and twirls.|The crowd cheers!|She won her first ribbon!")
t('ShyGirlRibbon', "I did it! My very first ribbon!|Thank you for believing in us. Please, take these!")
t('ShyGirlPractising', "One ribbon down! Now for the SUPER RANK!")
# --- Spinda
t('SpindaGirlOffer', "My SPINDA wandered into the ash grass and now I can't find it!|There are other SPINDA out there, but every SPINDA's spots are different.")
t('SpindaSpots0', "Mine has a big spot over its left eye, and a little one on its right ear!")
t('SpindaSpots1', "Mine has a spot shaped like a heart on its tummy, and none on its face!")
t('SpindaSpots2', "Mine has two spots on its right cheek, right next to each other!")
t('SpindaLooks0', "The SPINDA wobbles. A big spot over its left eye, a little one on its right ear.")
t('SpindaLooks1', "The SPINDA wobbles. A heart-shaped spot on its tummy, a clean face.")
t('SpindaLooks2', "The SPINDA wobbles. Two spots side by side on its right cheek.")
t('SpindaIsHers', "These are the spots she described! The SPINDA wobbled back toward her.")
t('SpindaNotHers', "Its spots don't match hers. It wobbles off.")
t('SpindaGirlThanks', "It came back! Oh, you silly SPINDA!|Thank you so much! Take these, please!")
t('SpindaGirlDone', "I put a bell on my SPINDA now. I'll always hear where it wobbles off to!")
# --- Torkoal
t('TorkoalOffer', "My old TORKOAL can't puff smoke any more. It just sits and sighs…|A CHARCOAL might help it. Do you have one?")
t('TorkoalNeedCharcoal', "Bring my TORKOAL a CHARCOAL, dear. Its shell needs a spark.")
t('TorkoalCharcoal', "A CHARCOAL! May I?|TORKOAL nibbled the CHARCOAL… and coughed one puff of smoke!|It's something! Here, have some of my LAVA COOKIES.")
t('TorkoalEmberHint', "It needs a real ember, though. From deep in FIERY PATH, behind the heavy boulders.|A strong POKéMON could push them aside.")
t('TorkoalSmokes', "The ember from FIERY PATH! TORKOAL!|Look at that smoke! It's like it's young again!|Here, this HEAT ROCK was on its shell for years. And… it laid an EGG! Please, raise it.")
t('GotTorkoalEgg', "{PLAYER} received an EGG!")
t('TorkoalNoRoom', "You've no room for the EGG, dear. Come back with a space in your party.")
t('EmberFound', "A coal still glows in the rock…|{PLAYER} wrapped the ember up carefully.")
# --- Photo
t('PhotographerOffer', "I climb this pass every day for one picture: a NUMEL at MT. CHIMNEY's crater edge, with the lava glowing behind it.|But no NUMEL lets me near! Could you take it?|Stand at the left edge of the crater with a NUMEL. I'll lend you my camera.")
t('PhotographerHint', "The left edge of MT. CHIMNEY's crater, with a NUMEL in your party!")
t('PhotographerThanks', "You got it? Let me see…|It's perfect! The lava, the NUMEL's happy face…|Take these! That shot is worth every one.")
t('PhotographerDone', "That photo's hanging in LAVARIDGE's inn now!")
t('PhotoPose', "{PLAYER} held up the NUMEL at the crater's edge…")
t('PhotoTaken', "Click! The photo came out beautifully!")
# --- Sandstorm
t('VictoriaOffer', "Oh, thank goodness, a trainer!|My youngest, VIVI, ran into the desert after a TRAPINCH! That was hours ago!|You have GO-GOGGLES? Please, find her!")
t('VictoriaWorried', "VIVI, where are you… Please find her in the desert!")
t('VictoriaThanks', "VIVI's home! She told me everything.|Thank you! Please take these. VIVI insisted on the SOFT SAND.")
t('DesertTrapinch', "A TRAPINCH blocks the way to VIVI!")
t('ViviStuck', "That TRAPINCH won't let me by! It keeps snapping!")
t('ViviSaved', "You saved me! I wanted to catch that TRAPINCH…|I'll run home before Mom worries more!")
# --- Fossil
t('PalaeontologistOffer', "Ah, a traveller! I'm camping here to study the desert's ruins.|There's a buried dig site by MIRAGE TOWER. A FOSSIL is set deep in its last room… the one you didn't take!|Dig it out and show me, would you?")
t('PalaeontologistHint', "The FOSSIL is at the back of the dig site by MIRAGE TOWER. Bring it to me!")
t('PalaeontologistThanks', "Magnificent! It's perfectly preserved!|Keep it, have DEVON bring it back to life. And take this for your trouble.")
t('PalaeontologistDone', "The desert keeps its secrets well. You keep finding them!")
# --- Derby
t('DerbyPoster', "“PETALBURG POND DERBY!|Bring us a CORPHISH of record size!|See the organiser by the pond.”")
t('DerbyAd', "The pond derby's on! Seen the poster in the POKéMON CENTER?")
t('DerbyTooSmall', "That's a fine POKéMON, but the derby wants an XL CORPHISH. Record size only!")
t('DerbyWinner', "Look at the size of that CORPHISH! That's a derby record!|Here's the prize!")
t('DerbyDone', "Your CORPHISH is still the record holder!")
# --- Noise
t('NoiseComplaint', "CAMPER: That roar again!|Every night, from RUSTURF TUNNEL! Nobody in VERDANTURF can sleep!|Somebody should go in there at night and see what it is…")
t('CamperStillNoisy', "The roar only comes at night. It's in RUSTURF TUNNEL, near our side!")
t('CamperThanks', "A LOUDRED? That explains it!|Finally, some sleep. Here, take these. I won't need my CHESTO BERRIES any more!")
t('Loudred', "A LOUDRED is roaring into the tunnel!")
# --- Rival
t('OldRivalIntro', "You're NORMAN's kid, aren't you? You've got his look.|Name's HOLT. I lost to your father, years ago, right outside this GYM.|I never forgot it. Let's see what his child is made of!")
t('OldRivalAgain', "Ready for round two? Show me NORMAN's fire!")
t('OldRivalDefeat', "Ha! Just like him!")
t('OldRivalAfter', "You fight like NORMAN… but with your own stubbornness.|Take this BLACK BELT. It was my coach's.|I'll keep training. When you're near the last GYM, I'll call for a rematch!")
t('OldRival2Call', "… … … … … …\n… … … … … Beep!|HOLT: It's HOLT. NORMAN's old rival!|I heard you're headed for SOOTOPOLIS. I'm at its GYM's door.|Come show me how far you've come!|… … … … … …\n… … … … … Click!")
t('OldRival2Intro', "You made it! I've been training day and night since PETALBURG.|This time, I'm not holding back!")
t('OldRival2Defeat', "I lost to both of you… and I'm glad.")
t('OldRival2After', "Go beat that GYM. Tell NORMAN HOLT says hello.|This EXPERT BELT is yours. You've earned it.")
# --- Ship's log
t('LogPage1', "A torn page of the ship's log!|“Day 12. Storm off ROUTE 108. The hull groans. I've locked the log in my cabin below the water line.”")
t('LogPage2', "Another page of the log!|“Day 13. The lower decks are flooding. The crew fled to the boats.”")
t('LogPage3', "A page of the log, stained with sea water!|“Day 13, night. Something moves in the cabin. It wears my old doll's face.”")
t('LogPage4', "The captain's last page!|“I leave the cabin to it. May the next one who dives there be braver.”")
t('LogComplete', "All four pages of the log… The captain's cabin is under the water, below the ship's lower deck.|Tucked in the last page was a SPELL TAG.")
t('Banette', "A BANETTE floats in the flooded cabin, clutching an old doll!")
t('CabinFound', "Among the captain's things, something was left behind…")
# --- Raft
t('RaftHelp', "FISHERMAN: Hey! Over here!|My raft drifted off in the current and now I'm stuck on this shoal!")
t('RaftBattle', "You came! The wild ones keep circling, and my SHARPEDO's getting edgy.|Before you tow me, let my team blow off steam! Battle me!")
t('RaftDefeat', "Whoa! You've got a strong team!")
t('RaftTow', "Alright, tow me home to PACIFIDLOG!|{PLAYER} towed the fisherman back through the currents…")
t('RolandThanks', "Home at last! I'd be fish food without you.|Take these. The DAMP ROCK kept my bait wet for years.")
t('RolandDone', "I tie my raft to the pier twice now!")
# --- Requests
t('BerryCartOffer', "Berries! Fresh berries!|Well, I would sell them, if I had any. My cart's empty!|Bring me one berry a day, a different kind each day, and I'll pay you back.")
t('BerryCartWaiting', "Today's berry: {STR_VAR_1}. Just one, please!")
t('BerryCartTake', "That's today's berry, {STR_VAR_1}! May I have it?")
t('BerryCartThanks', "Thank you! My cart's a little less empty. Here!")
t('BerryCartTomorrow', "That's all I need today. Come back tomorrow!")
t('ApprenticeOffer', "I'm RIKI's apprentice! He says I should spar with a new type every day.|Want to help me train?")
t('ApprenticeType', "Today's type is {STR_VAR_1}! Your first POKéMON has to be of that type.")
t('ApprenticeWrongLead', "Your first POKéMON has to be {STR_VAR_1}-type for today's spar!")
t('ApprenticeReady', "Your lead is {STR_VAR_1}-type! Ready to spar?")
t('ApprenticeDefeat', "Oof! RIKI's going to make me do push-ups…")
t('ApprenticeThanks', "Good spar! RIKI says to give these to anyone who beats me.")
t('ApprenticeTomorrow', "I'm beat for today. Tomorrow, another type!")
t('StallOffer', "This week's wanted! I buy one kind of item each week, and pay double!")
t('StallWaiting', "This week's wanted: {STR_VAR_1}. I pay double its price!")
t('StallTake', "That's this week's wanted, {STR_VAR_1}! Sell it to me?")
t('StallPaid', "Pleasure doing business! Here's ¥{STR_VAR_2}!")
t('StallNextWeek', "I've got what I need this week. Come back next week!")
t('BreederOffer', "I breed POKéMON, and each week I want to see one hatched by someone else.|It tells me so much about how they're raised!")
t('BreederWaiting', "This week's POKéMON: {STR_VAR_1}, hatched from an EGG. Show me one!")
t('BreederLovely', "What a healthy {STR_VAR_1}! Raised from the EGG, I can tell. Here's something for you!")
t('GranddaughterOffer', "Grandpa helps POKéMON remember moves! I want to see the moves he talks about!|Each week, show me one?")
t('GranddaughterWaiting', "This week, I want to see {STR_VAR_1}! Does one of your POKéMON know it?")
t('GranddaughterWow', "Wow! That's {STR_VAR_1}! Just like Grandpa said! Here, my Heart Scales!")
t('SizeOffer', "I record POKéMON of unusual size. Very small, very big…|Each week I'm after a different one.")
t('SizeWaiting', "This week's record: a {STR_VAR_2} one, of {STR_VAR_1}. It has to be in your party!")
t('SizeRecorded', "That {STR_VAR_1} is {STR_VAR_2}! Let me measure… Recorded! Here's your fee.")
t('NextWeek', "That's all for this week. Come back next week!")
t('TraineeOffer', "I'm training to join NORMAN's GYM! I spar once a day under a rule.|Want to go a round?")
t('TraineeRuleOne', "Today's rule: one POKéMON each! Only one in your party.")
t('TraineeRuleType', "Today's rule: one type! Every POKéMON in your party must be {STR_VAR_1}-type.")
t('TraineeRuleLevel', "Today's rule: no POKéMON above LV. {STR_VAR_1}!")
t('TraineeNotReady', "Your party doesn't follow today's rule. Sort it out and come back!")
t('TraineeReady', "You follow the rule! Shall we spar?")
t('TraineeDefeat', "I've still got a lot to learn!")
t('TraineePaid', "Great spar! Here's ¥{STR_VAR_2} from the GYM's fund.")
t('TraineeTomorrow', "One spar a day. Tomorrow, a new rule!")
t('TraineeTraining', "I'm training to join NORMAN's GYM! Beat him, and then we can spar.")
t('WeatherOffer', "You're a trainer who gets around! We need eyes on the weather.|Each day I'll name a route and a weather. Be there while it lasts!")
t('WeatherTask', "Today: {STR_VAR_1}, {STR_VAR_2}.|The season's weather comes and goes. Give it a little time there!")
t('WeatherSeen', "It's {STR_VAR_2} here on {STR_VAR_1}, as the INSTITUTE said!|{PLAYER} noted the weather. Time to report back.")
t('WeatherThanks', "Your report matches our readings! Thank you. Here's something from our lab.")
t('WeatherTomorrow', "That's today's watch done. Come back tomorrow!")
t('CarpenterOffer', "These treehouses need upkeep, and after that storm…|Each week I need materials. Bring them, and I'll make you something!")
t('CarpenterWaiting', "This week I need {STR_VAR_2} of {STR_VAR_1}.")
t('CarpenterTake', "You've got the {STR_VAR_1}! Hand it over?")
t('CarpenterPaid', "Perfect! Here's ¥{STR_VAR_2}, and a chair I made. FORTREE-made!")
t('CarpenterBusy', "I'm building treehouses. Watch your step on the walkways!")
t('AssistantNoCase', "I taste POKéBLOCKS for the judges. You'd need a POKéBLOCK CASE to bring me any!")
t('AssistantOffer', "I taste POKéBLOCKS for the judges! Each week, a colour and a level.")
t('AssistantWaiting', "This week: a POKéBLOCK, {STR_VAR_1}, of level {STR_VAR_2} or more!")
t('AssistantTake', "That's this week's POKéBLOCK! May I taste it?")
t('AssistantTastes', "Mmm! The judges will love this recipe! Here, for you.")
t('SalvagerOffer', "I salvage crates from the sea floor. Too many for me alone!|I'll mark a spot each day. Dive for the crate, and whatever's inside is yours.")
t('SalvagerSpot', "Today's crate is {STR_VAR_1}. Dive and look for it!")
t('SalvagerTomorrow', "One crate a day! I'll mark a new spot tomorrow.")
t('CrateFound', "There's a salvage crate here!|{PLAYER} pried it open!")
t('InternOffer', "CAPT. STERN ships parcels to places boats can't reach. You can soar there, right?|One parcel a day, delivered before the day's out!")
t('InternPlace', "Today's parcel goes to the\n{STR_VAR_1}.|Soar there and land. It has to be today!")
t('InternLate', "That parcel's from yesterday! It went bad…|Here's today's.")
t('InternTomorrow', "Today's parcel is delivered! Come back tomorrow.")
t('InternBusy', "I'm CAPT. STERN's intern. We ship to hidden places! Well, we'd like to…")
t('CourierDelivered', "{PLAYER} left the parcel by the marked stone.|A thank-you gift was waiting there!")

WEIGHT = {'{STR_VAR_1}': 12, '{STR_VAR_2}': 10, '{PLAYER}': 7}
def width(s):
    n = 0
    for k, w in WEIGHT.items():
        n += s.count(k) * (w - len(k))
    return len(s) + n

def wrap(par, limit=34):
    words = par.split(' ')
    lines, cur = [], ''
    for w in words:
        if cur and width(cur + ' ' + w) > limit:
            lines.append(cur); cur = w
        else:
            cur = (cur + ' ' + w) if cur else w
    if cur: lines.append(cur)
    return lines

def render(name, text):
    out = [f'JadeP2_Text_{name}:']
    pars = []
    for par in text.split('|'):
        lines = []
        for chunk in par.split('\n'):
            lines += wrap(chunk)
        pars.append(lines)
    parts = []
    for p, lines in enumerate(pars):
        for l, line in enumerate(lines):
            if l == len(lines) - 1:
                end = '$' if p == len(pars) - 1 else '\\p'
            else:
                end = '\\n' if l == 0 else '\\l'
            parts.append(f'\t.string "{line}{end}"')
    return '\n'.join(out + parts) + '\n'

import sys
used = set(re.findall(r'JadeP2_Text_(\w+)', open(__import__('pathlib').Path(__file__).resolve().parents[2] / 'data/scripts/jade_plan2.inc').read()))
missing = used - set(T); extra = set(T) - used
print('missing', sorted(missing)); print('extra', sorted(extra))
body = "@ Project Jade (G19-w): Quest plan 2's texts, for data/scripts/jade_plan2.inc. Written by jade/tools/plan2_texts.py:\n@ edit there.\n\n" + '\n'.join(render(k, v) for k, v in T.items())
open(__import__('pathlib').Path(__file__).resolve().parents[2] / 'data/scripts/jade_plan2_text.inc', 'w', newline='\n').write(body)

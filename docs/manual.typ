#let en = sys.inputs.at("lang", default: "de") == "en"
#let t(de, e) = if en { e } else { de }
#let l = t("de", "en")
#let pic(n, ..a) = image("/build/pics/" + n + ".png", scaling: "pixelated", ..a)
#let gruen = rgb("#228833")
#let gelb = rgb("#ffee22")
#let nacht = rgb("#001133")
#set document(title: "Lemons – " + t("Anleitung", "Manual"))
#set page(paper: "a5", margin: (x: 16mm, y: 16mm))
#set text(font: "Helvetica Neue", size: 9.5pt, lang: l)
#set par(leading: 0.62em)
#show heading.where(level: 1): it => block(above: 0pt, below: 10pt, sticky: true, text(17pt, gruen, weight: "bold", it.body))
#show heading.where(level: 2): it => block(above: 14pt, below: 7pt, sticky: true, text(11.5pt, gruen, weight: "bold", it.body))
#let taste(b) = box(fill: rgb("#eeeeee"), stroke: 0.5pt + rgb("#888888"), radius: 2pt, inset: (x: 4pt), outset: (y: 2.5pt), text(8.5pt, b))

#page(fill: nacht, margin: 0pt)[
  #v(28mm)
  #pic(l + "title", width: 100%)
  #v(12mm)
  #align(center, text(white, 13pt)[
    #t("Spielanleitung", "Instruction manual") \
    #v(2mm)
    #text(gelb)[Commodore Amiga · Atari ST]
  ])
]
#counter(page).update(1)
#set page(numbering: "1")

= #t("Rettet die Limonade!", "Save the lemonade!")
#t[
Eine Kiste reifer Zitronen ist aufgegangen. Die Früchte marschieren los: immer geradeaus, ohne nach links oder rechts zu schauen. Am Ende jeder Landschaft steht ein Krug, und dort wollen sie hinein. Von allein schaffen sie es nicht. Verteile Fähigkeiten an einzelne Zitronen und bringe genug von ihnen ans Ziel.
][
A crate of ripe lemons has burst open. The fruit marches off, always straight ahead and never looking where it is going. At the end of every landscape stands a jug, and that is where they want to be. They will not make it on their own. Give skills to individual lemons and bring enough of them home.
]
== #t("Spiel starten", "Starting the game")
#table(columns: (auto, 1fr), stroke: none, inset: (x: 0pt, y: 4pt), column-gutter: 10pt,
  [*Amiga*], t[Diskette `lemons.adf` in Laufwerk DF0: einlegen und einschalten.][Insert the `lemons.adf` disk into drive DF0: and switch on.],
  [*Atari ST*], t[Diskette `lemons.st` in Laufwerk A: einlegen und einschalten. Ein Farbmonitor ist nötig.][Insert the `lemons.st` disk into drive A: and switch on. A colour monitor is required.],
)
#t[512 KB Speicher genügen auf beiden Rechnern. Die Disketten-Abbilder laufen auch in Emulatoren.][512 KB of memory is enough on both machines. The disk images also work in emulators.]
== #t("Sprache wählen", "Choosing the language")
#t[Das Spiel beginnt auf Deutsch. Im Titelbild schaltet #taste[L] oder ein Klick auf die Zeile „L: ENGLISH“ auf Englisch um, und genauso wieder zurück.][The game starts in German. On the title screen, press #taste[L] or click the line “L: ENGLISH” to switch to English, and do the same to switch back.]
== #t("So läuft ein Level ab", "How a level works")
#t[
Die Tafel vor jedem Level nennt die Zahl der Zitronen, das Ziel und die Zeit. Ein Level ist geschafft, wenn genug Zitronen im Krug sind. Alle 20 Level lassen sich im Titelbild von Anfang an direkt wählen.
][
The panel before each level shows the number of lemons, the target and the time. You complete a level by getting enough lemons into the jug. All 20 levels can be selected on the title screen right from the start.
]
#v(4pt)
#align(center, pic(l + "brief", width: 62%))

#pagebreak()
= #t("Die sechs Fähigkeiten", "The six skills")
#t[Fähigkeit in der Leiste wählen, dann eine Zitrone anklicken. Die Zahl neben dem Symbol zeigt den Vorrat.][Choose a skill in the panel, then click a lemon. The number next to the icon shows how many you have left.]
#v(3pt)
#let sk(n, name, body) = (pic("icon" + str(n), width: 13mm), [*#name* #h(4pt) #taste(str(n + 1)) \ #body])
#table(columns: (15mm, 1fr), stroke: none, inset: (x: 0pt, y: 5pt), column-gutter: 8pt, align: (center + horizon, left + horizon),
  ..sk(0, t("Blatt", "Leaf"), t[Bei jedem tieferen Fall segelt die Zitrone schräg nach vorn und landet weich. Wirkt dauerhaft.][Whenever the lemon falls some way, it glides forward at a slant and lands softly. Lasts for the whole level.]),
  ..sk(1, t("Schale", "Peel"), t[An der nächsten Kante rollt die Zitrone ihre Schale als waagerechte Brücke aus. Sie reicht 48 Bildpunkte weit.][At the next edge, the lemon unrolls its peel as a level bridge. It spans 48 pixels.]),
  ..sk(2, t("Ranke", "Vine"), t[Die Zitrone schlägt Wurzeln und wächst bis zu 56 Bildpunkte hoch. Andere klettern an ihr auf die nächste Stufe. Pflanze sie dicht vor die Wand. Sie selbst zählt als verloren.][The lemon takes root and grows up to 56 pixels tall. Others climb it to reach the next ledge. Plant it close to the wall. The lemon itself counts as lost.]),
  ..sk(3, t("Wender", "Turner"), t[Die Zitrone bleibt stehen und schickt alle anderen zurück. Ein zweiter Klick mit dem Wender lässt sie wieder laufen und kostet nichts.][The lemon stands still and sends all the others back. Click it again with the turner skill to set it free, at no cost.]),
  ..sk(4, t("Säure", "Acid"), t[Die Zitrone ätzt sich sofort senkrecht nach unten, bis sie ins Freie fällt oder auf Stein trifft.][The lemon immediately eats its way straight down until it drops into the open or hits stone.]),
  ..sk(5, t("Spritzer", "Squirter"), t[An der nächsten Wand spritzt sich die Zitrone waagerecht hindurch. An Stein kehrt sie um.][At the next wall, the lemon squirts its way straight through. Stone makes it turn back.]),
)
#block(fill: rgb("#f3f8e8"), inset: 8pt, radius: 3pt, width: 100%)[
#t[*Vormerken:* Blatt, Schale und Spritzer kannst du im Voraus vergeben. Farbige Punkte über dem Kopf zeigen, was eine Zitrone bei sich hat: Grün für Blatt, Weiß für Schale, Blau für Spritzer.][*Planning ahead:* leaf, peel and squirter can be handed out in advance. Coloured dots above the head show what a lemon is carrying: green for leaf, white for peel, blue for squirter.]
]

#pagebreak()
= #t("Steuerung", "Controls")
#pic(l + "play", width: 100%)
#v(4pt)
#table(columns: (auto, 1fr), stroke: (x, y) => if y > 0 { (top: 0.4pt + rgb("#cccccc")) }, inset: (x: 0pt, y: 5pt), column-gutter: 12pt,
  t[Linke Maustaste][Left mouse button], t[Knopf drücken oder Fähigkeit vergeben][Press a button or give a skill],
  t[Rechte Maustaste, #taste[P]][Right mouse button, #taste[P]], t[Pause. Fähigkeiten lassen sich auch in der Pause vergeben.][Pause. You can still hand out skills while paused.],
  [#taste[1] – #taste[6], #taste[F1] – #taste[F6]], t[Fähigkeit wählen][Choose a skill],
  taste[F], t[Schnellvorlauf ein und aus][Fast forward on and off],
  taste[M], t[Musik ein und aus][Music on and off],
  taste[L], t[Sprache wechseln (im Titelbild)][Switch language (title screen)],
  [#taste[←] #taste[→]], t[Level wählen (im Titelbild)][Choose a level (title screen)],
  [#taste[Esc]], t[Level beenden, zurück zum Titel, Spiel verlassen][End the level, return to the title, quit the game],
)
#t[Zeigst du auf einen Knopf der Leiste, erklärt die Statuszeile, was er tut. Das rote Kreuz beendet den Level mit dem aktuellen Stand. Wer am Ende noch herumsteht, etwa Wender und Ranken, platzt. Am Ergebnis ändert das nichts, und ein Klick überspringt es.][Point at a button in the panel and the status line explains what it does. The red cross ends the level with the current result. Any lemons still standing around at the end, such as turners and vines, burst. This does not affect the result, and a click skips it.]

#pagebreak()
= #t("Gefahren", "Dangers")
#t[
- *Tiefe Stürze:* Mehr als 60 Bildpunkte freier Fall enden als Zitronenmatsch. Das Blatt schützt davor.
- *Flüssigkeit:* Zitronen können nicht schwimmen.
- *Reiben:* Wer auf eine Küchenreibe tritt, wird Zitronenabrieb.
- *Zeit:* Ist sie abgelaufen, zählt, was im Krug ist.
][
- *Long falls:* more than 60 pixels of free fall ends in lemon mush. The leaf prevents this.
- *Liquid:* lemons cannot swim.
- *Graters:* step on a kitchen grater and you are lemon zest.
- *Time:* when it runs out, whatever is in the jug counts.
]
== #t("Die 20 Level", "The 20 levels")
#set text(8.3pt)
#let lv = (
  ("Frisch gepflückt", "Freshly picked", 10, 6, "2:30", "Unter dem Boden geht es weiter.", "There is more below the floor."),
  ("Blatt im Wind", "Leaf on the wind", 10, 7, "2:30", "Jede Zitrone braucht ihr eigenes Blatt.", "Every lemon needs a leaf of its own."),
  ("Schalenweg", "Peel street", 12, 9, "2:30", "Rüste gleich die erste Zitrone aus.", "Equip the very first lemon."),
  ("Sauer macht lustig", "Sour power", 12, 10, "3:00", "Zwei Wände, zwei Spritzer.", "Two walls, two squirters."),
  ("Hoch hinaus", "Onward and upward", 12, 8, "3:00", "Jede Stufe kostet eine Zitrone.", "Every step costs one lemon."),
  ("Hier geht’s nicht weiter", "No way through", 14, 10, "3:00", "Erst beide Seiten sichern, dann nach unten.", "Secure both sides first, then go down."),
  ("Ranke trifft Schale", "Vine meets peel", 14, 10, "3:30", "Die erste Zitrone oben baut die Brücke.", "The first lemon at the top builds the bridge."),
  ("Vorsicht, Reibe!", "Mind the grater!", 10, 7, "3:30", "Eine Zitrone darf mehrere Fähigkeiten tragen.", "One lemon may carry several skills."),
  ("Etagenwohnung", "Split-level living", 16, 11, "4:00", "Suche die Stelle ohne Stein.", "Find the spot without stone."),
  ("Die letzte Limonade", "The last lemonade", 20, 13, "5:00", "Durch, hinüber, hinauf.", "Through, across, up."),
  ("Zwei Fenster nach unten", "Two windows down", 12, 10, "3:00", "Achte auf den Stein unter der Erde.", "Watch for the stone below the soil."),
  ("Einer für alle", "One for all", 12, 10, "2:30", "Drei Aufgaben, drei Zitronen.", "Three jobs, three lemons."),
  ("Luftpost", "Air mail", 10, 7, "3:00", "Ein Blatt trägt mehr als einmal.", "A leaf carries you more than once."),
  ("Nadelöhr", "Eye of the needle", 14, 12, "3:00", "Setze die beiden Löcher versetzt.", "Do not line up the two holes."),
  ("Meisterpresse", "Master squeezer", 18, 13, "4:00", "Unten wartet noch einmal ein Abgrund.", "Another drop is waiting below."),
  ("Netz mit Geschmack", "A tasty safety net", 12, 11, "2:30", "Halte die anderen auf, bis das Netz hängt.", "Hold the others back until the net is up."),
  ("Blühende Brücken", "Bridges in bloom", 14, 12, "3:00", "Gib den Spritzer nicht zu früh aus.", "Do not hand out the squirter too early."),
  ("Der saure Turm", "The sour tower", 14, 12, "2:30", "In der Kammer nach links spritzen.", "Squirt to the left inside the chamber."),
  ("Wendeltreppe", "Spiral staircase", 16, 12, "2:30", "Die erste Ranke gehört ganz nach links.", "The first vine belongs on the far left."),
  ("Der letzte Tropfen", "The last drop", 20, 18, "4:00", "Unten baut die Vorderste die Brücke.", "Down below, the front lemon builds the bridge."),
)
#table(columns: (auto, auto, auto, auto, 1fr), stroke: (x, y) => if y > 0 { (top: 0.4pt + rgb("#cccccc")) }, inset: (x: 3pt, y: 3.6pt),
  table.header([], [*Level*], t[*Ziel*][*Target*], t[*Zeit*][*Time*], t[*Tipp*][*Hint*]),
  ..lv.enumerate().map(((i, v)) => ([#(i + 1)], if en { v.at(1) } else { v.at(0) }, if en [#v.at(3) of #v.at(2)] else [#v.at(3) von #v.at(2)], v.at(4), if en { v.at(6) } else { v.at(5) })).flatten()
)
#v(1fr)
#align(center)[#pic("wave", width: 14mm) \ #t[Viel Spaß und gutes Gelingen!][Have fun and good luck!]]

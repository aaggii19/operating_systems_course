# Übungsblatt 1 Gabriel Aguirre

## Aufgabe 1

1. Der Benutzermodus hat weniger Funktionen zur Verfügung als der Kernmodus. Insbesondere benötigen die Funktionen des Kernmodus mehr Privilegien.

2. 
- a) Interrupts werden verwendet um vom Benutzermodus in den Kernmodus zu springen, somit darf nur der Kern diese sperren und wieder freigeben, da sonst mitunter Programme welche Interrupts benötigen nicht mehr funktionieren würden, wenn die Interrupts gesperrt bleiben.

- b) Das Lesen der aktuellen Systemzeit ist eine nicht kritische Funktion und kann somit auch im Benutzermodus zur Verfügung stehen.

- c) Das Setzen der aktuellen Systemzeit sollte nur im Kernmodus erlaubt sein, da wilkürliches ändern dieser Schaden anrichten kann an Programmen, welche für ihre Funktion auf diese angewiesen sind.

- d) Das Ändern der Speicherzuordnungstabelle sollte nur im Kernmodus erlaubt sein, da hier leicht grosser Schaden angerichtet werden kann oder ein Angreifer so an Daten eines anderen Programmes kommen kann.

3. 
- Durch virtualisieren des Speicherraums können mehrere Speichermodule, welche alle ihre eigenen Controller verwenden, zu einem einzelnen, zusammenhängenden Speicher abstrahiert werden, wodurch das Datenmanagement für auf dieser neuen Abstraktionsschicht vereinfacht wird.
- Durch virtualisiern des Speicherraums kann bis zu einem gewissen Auslastungsgrad auch eine höhere Performance erzielt werden, indem man die zu speichernden Inhalte auf alle Speichermodule verteilt, siehe RAID 0.

4. Wenn das Programm während des Lesevorgangs nicht blockiert wird kann es passieren, dass das Programm etwas zurück in das File schreiben soll. Passiert dies, so könnte das Programm entwas anderes einlesen, als das was es eigentlich hätte einlesen sollen. Dies ist also ein Race Condition.

## Aufgabe 2
1. 
- a) Da an PCs eine vielzahl an unterschiedlichster Komponenten von verschiedenen Herstellern angeschlossen und entfernt werden können muss das Betriebssystem fähig sein mit diesen arbeiten zu können und dies auch zu bewerkstelligen während das System läuft (kein Neustart erforderlich).

- b) Da eingebettete Systeme oft in low power und resourcenarmen Umgebungen verwendet werden muss das Betriebssystem sehr effizient/performant sein. In wearable Systemen soll zudem die Echtzeitanforderung erfüllt sein.

- c) Betriebssysteme für Sensorknoten müssen fähig sein sich dynamisch an die Anzahl verbundener Sensoren anpassen zu können im Falle, dass einige Sensoren ausfallen oder hinzugefügt werden. Der Verlust von Daten in solchen Fällen muss vermieden werden für die Sensorknoten, welche korrekt angeschlossen sind. "Selbstreparatur" im Sinne der zuvor genanten Fällen ist gewollt.

- d) Inputs bei Echtzeitbetriebssystemen müssen innerhalb einer festgelegten Zeit fertig bearbeitet worden sein. Je nach System können von der Echtzeitanforderung Menschenleben oder die Relevanz des Outputs abhängen.

2. Multiprogrammiersysteme versuchen die Zeit in der die CPU genutzt wird zu maximieren durch viele Programme, die die CPU gleichzeitig verwenden (auch von verschiedenen Benutzern). Bei Timesharing-Systemen verfügt jeder Benutzer über sein eigenes Terminal und bekommt den Eindruck er alleine würde die CPU verwenden, somit soll die CPU-Zeit auf mehrere Benutzer verteilt werden. Während bei Timesharing-Systemen den Benutzer immer Kapazitäten der CPU zur Verfügung stehen muss dies nicht jederzeit gegeben sein bei Multiprogrammiersystemen.

## Aufgabe 3

1. 
|Name |Symbol |b=2 |
|:--- |:--- |:--- |
|yobi |Yi |80|
|zebi |Zi |70|
|exbi |Ei |60|
|pebi |Pi |50|
|tebi |Ti |40|
|gibi |Gi |30|
|mebi |Mi |20|
|kibi |Ki |10|

2. Zweierpotenzen von Datenmengen, welche ein Vielfaches von 10 im Exponenten haben werden mit dem binären Präfix gekennzeichnet. Also Datenmengen wie 2^10 = 1024 Bit sind 1 kibi, 2^20 = 1'048'576 Bit sind 1 mebi,...

3. 1 TiB ist 99'511'627'776 Byte grösser als 1 TB, somit ist hat die SSD eine Kapazität von 0,9095 TiB.

## Aufgabe 4

1. 
- a) Die maximale Durchsatzrate einer k-stufigen Pipeline kann mit Hilfe der Formel T_k = (k + n-1)*t berechnet, wobei t die Zykluszeit der Pipeline ist und T_k die Gesamtlaufzeit über n Befehle. Wenn wir für T_k 1 Sekunde, für k 3 und für t 3 Nanosekunden einfügen und nach n lösen so erhalten wir 333'333'331,3 Befehle, welche in einer Sekunde abgearbeitet werden können. Zur Zykluszeit der Pipeline müsste auchnoch der Zusatzaufwand, welcher durch Zwischenspeicherung der Ergebnisse in Pipeline-Registern aufkommt betrachtet werden, wurde hier jedoch vernachlässigt.

- b) Gleiches Vorgehen wie bei a). Wir erhalten eine Durchsatzrate von 199'999'996 Befehlen.

2. 
- a) (2ns * 95 + 10ns * 3 + 10'000'000ns) / 100 = 100'002,3ns

- b) Die Zugriffszeit des externen Speichers dominiert stark, obwohl nur 1% der gesuchten Daten dort ausgelesen werden müssen. Sucht man nur auf Cache und Arbeitsspeicher erhielte man eine durchschnittliche Zugriffszeit von 2.323ns.

- c) x = (2002,395ns * 100) / (2ns * 95 + 10ns * 4) = 870,607ns

## Aufgabe 5

2. 
- -std=c11 bedeutet, dass der Compiler gemäss dem C11 Standard compiliert.
- -g steht für debug, also werden die default debug Informationen generiert.
- -Wall bedeutet, dass alle warning messages eingeschaltet sind.
- -Wpedantic eine flag, welche die Regeln der Compilierung noch strikter macht. Bestimmte Extensions und manche Programme die dem ISO C Standard nicht folgen werden verboten. Der ISO C Standard wird durch die -std flag bestimmt.

3. Es werden drei zusätzliche Dateien erzeugt neben der .out Datei.
- Eine .i Datei, welche neben dem geschriebenen Code noch den Code der includierten Bibliotheken enthält und Code des Preprozessors.
- Eine .s Datei welche das Programm in Assembler beinhaltet.
- Eine .o Datei welche der Object Code des Programms ist, also Maschinencode für die Maschine für die das Programm übersetzt wurde.

## Aufgabe 6

1. -lm besteht aus zwei Teilen. l steht für verlinke eine Bibliothek und m steht für die Mathe Bibliothek. Wenn man Programme schreibt, welche Funktionen aus cmath benutzen, so braucht man diese Flag, damit der Compiler die Referenz auf solche Funkionen hat.

2. Man kann die Sinuswerte zuerst berechnen, diese in einem zweidimensionalen Array speichern und dann das Array von oben nach unten in der Konsole ausgeben lassen.

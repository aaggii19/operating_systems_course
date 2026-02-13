# Übungsblatt 4

## Aufgabe 1

1. Addressbereiche, Verlagerung oder Verschiebung von Programmcode, Swapping, virtueller Speicher, Paging, Segmentation.

2. Bei Swapping wird, sollte mehr RAM benötigt werden als momentan frei ist, ein momentan inaktiver Prozess aus dem RAM in den Hauptspeicher verschoben um für einen anderen Prozess mehr Speicher frei zu machen.

3. Virtueller Speicher vergrössert den Speicherbereich über die Grenzen des verbauten RAMs hinaus. Ausserdem abstrahiert es die vorhandenen Speichermodule zu einem einzelnen zusammenhängenden Speicher und vereinfacht so den Zugriff auf diese. Durch virtuellen Speicher und Paging kann das Betriebssystem ausserdem für ein Programm den Anschein erwecken, dass es keine Lücken in dem ihm zugewiesenen Addresraum gibt, obgleich dies nicht im physischen Speicher zutreffen muss. Ein weiterer Punkt ist, dass virtueller Speicher die Implementierung von Schutzmechanismen ermöglicht durch Separierung Speicheraddressen von sowohl Programmen untereinander, als auch zum Betriebssystem.

4. Die MMU übersetzt die virtuellen Addressen in physische Addressen und ist somit ein integraler Bestandteil des virtuellen Speichers.

5. Hoch performante Systeme auf welchen man die grösstmögliche Performance erzielen will benötigen keinen virtuellen Speicher. Solche Rechner sind meist speziell für eine Aufgabe optimiert und können so höhere Performance erzielen durch direktes Speichermanagement als durch zusätzliche Abstrahierung.

6. Ein Segmentation Fault kann auch durch nicht korrekt funktionierende Hardware ausgelöst werden. Z.B. durch zu starkes Übertakten von Speichermodulen wird nicht korrekt ausgelesen.

7. Ja, der gesamte Prozess wird ausgelagert. Wenn wir von feinerer Granularität reden, dann wären wir bereits beim Paging.

## Aufgabe 2

1. Der Scheduler wird O(1) genannt, weil er die Prozesse extrem schnell schedulen kann, da er lediglich zwei Arrays, in denen er Pointer auf die Prozesse speichert, benutzt für den Schedule. Wann immer ein Prozess sein Zeitquantum aufgebraucht hat wird er vom aktiven Array zum verbrauchten Array verschoben. Ist das aktive Array leer, so tauschen beide Arrays die Plätze und ein neuer Schedulingdruchlauf fängt an. Der Scheduler analysiert auch anhand der I/O-Operationen eines Prozesses ob er ein interaktiver Prozess ist oder nicht und vergibt dem entsprechend höhrere Prioritäten, welche sich in unterschiedlich langen Zeitquanta niederschlagen.

2. Bevor jeder CPU eine eigene runqueue erhielt bestand das Problem, dass wann immer ein Prozess blockte, dann mussten alle andern Prozesse und damit auch CPUs warten. Dadurch, dass jede CPU ihre eigene runqueue nun hat müssen nicht mehr n-1 Prozesse auf den n-ten Prozess warten.

3. Die Zugriffszeit auf ein Element im Baum um herauszufinden welcher Prozess als nächstes laufen soll erfolgt in konstanter Zeit, während ein neues Element in die Runqueue einzufügen logarithmische Zeit braucht. Die Elemente werden gemäss ihrer verbrauchten CPU Zeit im Baum angeordnet, wobei das linkeste Element das ist, welches am wenigsten Zeit benutzt hat.

## Aufgabe 4

## Aufgabe 5

1.  
Der zu verschiebende Speicher hat die Grösse 4GiB = 2^32 Byte  
Ein Wort hat die Grösse 32Bit = 4 Byte = 2^2 Byte  
Eine Verschiebeoperation dauert 8ns = 2^3 * 10^-9s  
  
=> 2^32 Byte / 2^2 Byte = 2^30 Verschiebeoperationen  
=> 2^30 \* 2^3 \* 10^-9s = 8.59s  
  
Die 4GiB werden in 8.59 Sekunden Verdichtet.

2.  
First Fit füllt die Lücken 20 MB mit 12 MB, 10 MB mit 10 MB und 18 MB mit 9 MB.  
Next Fit füllt die Lücken 20 MB mit 12 MB, 18 MB mit 10 MB und 11 MB mit 9 MB.
Best Fit füllt die Lücken 12 MB mit 12 MB, 10 MB mit 10 MB und 11 MB mit 9 MB.
Worst Fit füllt die Lücken 20 Mb mit 12 MB, 18 MB mit 10 MB und 15 MB mit 9 MB.
# Übungsblatt 5

## Aufgabe 1

1. Paging löst das Problem, dass falls ein Programm mehr Speicher benötigt als RAM im System vorhanden ist, dann kann es trotzdem funktionieren, ohne dass der Programmierer etwas am Programm ändern muss. Es werden nur die (momentan) benötigten Teile geladen und die nicht mehr benötigten ersetzt.

2. Beim Swapping schreibt das Betriebssystem, wenn der nächste geschedulte Prozess mehr Speicher benötigt als frei ist, einen Prozess, welcher momentan inaktiv ist in den Hauptspeicher um Platz zu schaffen. Beim Paging werden aktuell geladene Teile eines Prozesses ausgewechselt gegen andere Teile des gleichen Prozesses, welche dringend benötigt werden, damit der Prozess weiter arbeiten kann.

3. Das Betriebssystem hat die Kontrolle beim Paging. Bei Overlays liegt das Memory Management in den Händen des Programmierers.

4. Eine Page ist ein Stück des virtuellen Addressraums von festgelegter Grösse. Ein Page Frame ist ein Stück des physischen Speicherraums in welchen Pages geladen werden.

5. Pages dürfen höchstens so gross wie Page Frames sein, da es sonst zu Overflow in den nächstens Page Frame kommt. Normalerweise sind Pages gleich gross wie Page Frames, da sonst Fragmentierung des Speichers begünstigt wird.

6. Da die Umrechnung und der Zugriff auf die entsprechnde Speicherzelle im Page Frame extrem schnell (weniger als 1 ns) erfolgen muss, wäre es viel langsamer eine virtuelle Speicheraddresse in eine physische umzurechnen, anstatt Bit Mask und Bit Shift zu verwenden, wenn Pages nicht die Grösse einer Zweierpotenz hätten. Es geht hier wirklich um die grösstmögliche Geschwindigkeit.

7. Das Betriebssystem bzw. MMU benötigt Page Tables um effizient auf gesuchte Page Frames zugreifen zu können. Page Tables liefern gleichzeitig eine Übersicht über welche Page Frames belegt sind und welche nicht.

8. Wenn ein Prozess auf Daten zugreifen will, welche sich nicht in seinen aktuell geladenen Pages befinden, so wird ein Page Fault ausgelöst und das Betriebssystem muss den gesuchten Page Frame laden, damit der Prozess fortfahren kann.

9. Durch Segmentierung können zusätzliche Sicherheitsvorkehrungen eingerichtet werden, da man jedem Segment separat Zugriffsrechte zuordnen kann. Jedes Segmeent wird als vom restlichen Speicher unabhängiger, kontinuierlicher Speicher gesehen, was Linking einfacher macht.

10. Ja, dies ist der Fall bei mehrstufigen Page Tables.

## Aufgabe 2

Da 128 Werte in einen Page Frame passen ist unser Array aus insgesamt 32 Page Frames aufgebaut. Da C Arrays in row-major order speichert liegen immer Zwei Zeilen des 2D-Arrays in einem Page Frame.

In Fragment B wird das Array in tow-major Reihenfolge ausgelesen, somit muss jeder Frame bloss einmal geladen werden. Angenommen beim Programmstart werden die ersten drei Pages nicht mit in die verfügbaren Page Frames geladen, dann gibt es insgesamt 32 Page Faults.  

In Fragment A wird das Array in column-major Reihenfogle ausgelesen, somit gibt es immer nach Zwei Speicherzugriffen einen Page Fault.  
32 * 64 = 2048  
Also gibt es insgesamt 2048 Page Faults.

## Aufgabe 3

|Ausdruck |Beschreibung |
|:--- |:--- |
|v | Der Wert der Variablen v |
|&v |Die Addresse der Variablen v |
|*p |Der Wert der an der Speicheraddresse auf die p zeigt gespeichert ist (Dereferenzierung). |
|a[2] |Der Wert der an dritter Stelle im Array a gespeichert ist. |
|**p |Der Wert, der an der ersten Stelle des 2D-Arrays gespeichert ist, auf welches p zeigt. |

## Aufgabe 4

1 KiB sind 2^10 Bits (Würde KiB nicht eigentlich 2^10 Bytes sein? Aber dann würde es in dieser Aufgabe nur auf Page 0 zugegriffen werden.), somit bleiben 6 Bits bei einer 16-Bit Addresse für die Page Nummer.

1. 5555 in binär: 1 0101 1011 0011  
Auf 16 Bit auffüllen: 0001 0101 1011 0011  
Nach enfernen des 10 Bit offset bleibt 0001 01 übrig, was Page Nummer 5 ist.  
Page 5 liegt in Page Frame 0.  
0 in binär ist 0000 00.  
Nach Zusammensetzen der Page Frame Nummer mit der Addresse auf welche innerhalb der Page zugegriffen wird erhalten wir als physische Addresse: 0000 0001 1011 0011.

2. 4100 in binär: 1 0000 0000 0100  
In 16-Bit: 0001 0000 0000 0100  
Offset entfernen für Page Nr.: 0001 00 => 4  
Page 4 ist nicht in einem Page Frame geladen.  
=> Page Fault

3. 2048 in binär: 1000 0000 0000  
In 16-Bit: 0000 1000 0000 0000  
Offset entfernen: 0000 10 => 2  
Page 2 liegt in Page Frame 3 => 0000 11  
Physische Addresse: 0000 1100 0000 0000

4. 2047 in binär: 111 1111 1111  
In 16-Bit: 0000 0111 1111 1111  
Offset entfernen: 0000 01 => 1  
Page 1 liegt in Page Frame 7 => 0001 11  
Physische Addresse: 0001 1111 1111 1111

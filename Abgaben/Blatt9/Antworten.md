# Übungsblatt 9

## Aufgabe 1

1. Touchscreen

2. Durch Einsatz von DMA wird Overhead deutlich verkleinert und es wird CPU-Zeit gespart. Einzelne Programme müssen durch DMA in diesem Fall vielleicht etwas länger warten, das gesamte System wird jedoch performanter.

3. Wenn mehrere Dateien gedruckt werden sollen, so kann der Drucker nicht alle gleichzeitig verarbeiten. So werden potenzielle Deadlocks vermieden.

4. Im Falle, dass man von mehreren Prozessen gleichzeitig etwas in die Cloud hochlädt, so muss der Netzwerktreiber wiedereintrittsfähig sein, da sonst zu sendende Packete des einen Prozesses von einem anderen Überschrieben werden können.

5. Da Interrupts notwendig sind kann bei zu häufigen Lese- und Schreibzugriffen die Performance stark sinken wegen der Mode Switches.

6. 1 Yobibyte = 1048576 Exbibyte

7. Ein Hard Link ist ein Synonym für ein File, während ein Symbolic Link ein File ist, welches auf ein anderes File im Filesystem verweist, aber selber keine Daten enthält.

8. Sie sind im User Space implementiert, da sie System Calls machen müssen, also unprivilegiert sind. Es würde auch nicht viel Sinn machen eine printf oder scanf Funktion im Kernel Space zu haben, da der Kernel selbst keinen stdin oder stdout verwendet.

## Aufgabe 2

1. 32b/50ns * 2^30/10^9 = 0.687 Gib/s  
0.687Gib/s * 1B/8b = 0.0859 GiB/s

2.  
a)  Im Wortmodus benötigt der Transfer n*(a+b) Zeit. Im Blockmodus wird der Transfer nach a + n*b Zeit abgefertigt.  
b) Der Blockmodus ist klar schneller.  
c) Speedup = Wortmodus / Blockmodus = n(a+b)/(a+nb) = (a+b) / (a/n + b)  
lim n -> infty => (a+b) / b = (a+1) / b

## Aufgabe 3

1. 

2. 

3. 

4. 

## Aufgabe 4

2. 

- Man kann das Struct so verändern, dass andere Daten darin gespeichert würden und übergibt dann die einzelnen variablen ebenfalls mit in die Funktionen.  
Stärken: Man kann clist simpel erweitern.  
Schwächen: Wenn man nicht den kompletten Knoten füllen will muss man zusätzliche Funktionen schreiben, die nur Teile füllen.

- Man erstellt zuerst den gewünschten Knoten und gibt diesen dann den entsprechenden Funktionen mit um ihn anzuhängen.  
Stärken: Man kann einfach nicht komplett gefüllte Knoten hinzufügen.  
Schwächen: Man braucht zusätzliche Funktionen um Knoten später noch weiter zu füllen. Es braucht viele Tests um sicherzugehen, dass nicht auf eine uninizialisierte Variable zugegriffen wird.

- Man kann für jede einzelne Art von Variablen parallel zur Hauptliste eine separate Liste führen.
  Stärken: Man hat viele Freiheiten für das Hinzufügen und Löschen von Teilen der Knoten.  
  Schwächen: Schrecklich viel Code um die Konsistenz zu wahren. Sonst viel Aufwand. Don't do this. (Mir ist nichts anderes als diese dritte Option eingefallen.)

3. Bei clist_remove müssten wir erst durch die komplette Liste durchgehen um das Listenelement vor dem zu entfernenden Element zu finden und die beiden benachbarten Knoten somit korrekt aneinander zu hängen.

4. Wenn clist_insert_after nicht so implementiert ist, dass der next Zeiger, bei der zuvor leeren Liste, auf das nun einzige Element in der Liste zeigt so würde clist_remove_after versuchen einen Speicherblock zu dealloziieren, welcher garnicht existiert hat.
# Übungsblatt 2 Gabriel Aguirre

## Aufgabe 1

1. Ein Prozess ist eine Instanz des statischen Programmcodes.

2. Ein PCB ist eine Datenstruktur, welche zahlreiche Informationen enthält, welche für die reibungslose Funktionsweise von Prozessmanagement im Betriebssystem erfordert werden. Einige Einträge im PCB sind: Der Zustand des Prozesses, die ID des Prozesses, der Program counter, verschiedene Register welche der Prozess benutzt, die Position im virtuellen Addressraum des Betriebssystems, die Rücksprungaddresse,...

3. Bei einem Moduswechsel wechselt das Betriebssystem vom User mode zum Kernel mode oder umgekehrt. Bei einem Prozesswechsel wird der Zustand des aktuellen Prozesses gespeichert und ausgewechselt durch einen anderen Prozess, welcher dann erstmal CPU Zeit bekommt, bis es zum nächsten Prozesswechesl kommt.

4. Prozesse erhalten vom Betriebssystem ihren eigenen Addressraum und Resourcen zugewiesen, wohingegen Threads diese mit ihrem Elternprozess teilen. Es gibt auch noch andere Aspekte so wie, dass Threads die Rechte ihres Elternprozesses erben und in Sachen Performance gibt es ebenfalls Unterschiede, z.B. ist es sehr viel schneller neue Threads zu erstellen als Prozesse, da Threads wie bereits erwähnt sich ihre Resourcen mit ihrem Elternprozess teilen.

5. Ja, die Threads teilen sich zwar Addressraum und Resourcen, aber jeder erhält seinen eigenen Stack für lokale Variablen, Funktionsparameter, etc.

6. Ein Vorteil von Implementation im User space ist, dass kein trap um in den Kernel mode zu wechseln notwendig ist um den für den CPU aktiven Thread zu wechseln. Dadurch sind diese Threads performanter. Ein Nachteil ist, dass wenn ein Thread läuft, so kann die CPU erst wieder frei gegeben werden wenn der Thread von sich aus die Kontrolle abgibt. Dies kann aber umgangen werden indem eine clock im Betriebssystem eingebaut wird, welche nach einer bestimmten Zeit in der das Betriebssystem ohne Kontrolle war einen Interrupt ausführt, worduch die Kontrolle an das Betriebssystem zurückkehrt.

7. Programme können nicht auf Stacks im Kernel Space zugreifen, somit diesen auch nicht manipulieren. Es wäre ein Sicherheitsrisiko wenn sie dies könnten, genauso wie es eines wäre, wenn man den Stack eines unterbrochenen Programmes verwenden würde, da man dann nicht sicher sein kann, dass das Programm nicht einen Teil des Stacks, welchen das Betriebssystem verwenden will verändert hat.

## Aufgabe 2

1. Es gibt 32 Mögliche Szenarien von Programmen welche entweder laufen oder warten. Wenn alle mit der Wahrscheinlichkeit 1/2 warten, dann wird im Mittel auch die hälfte der CPU-Zeit verschwendet.
Zählt man alle wartenden Programme über alle möglichen Kombinationen zusammen so erhält man 80 wartende Programme von 160 Programmen insgesamt, somit wartet 1/2 der Programme.

2. Wenn das Betriebssystem 768 MiB belegt, so bleiben noch 15,25 GiB frei. Jeder Prozess belegt 0,25 GiB, somit können maximal 61 Prozesse laufen.  
Um auf das 1% zu kommen muss die Leerlaufzeit aller Prozesse in der Summe 0.01 ergeben. Somit darf jeder Prozess nur 0.016% der Zeit auf I/O warten um auf eine Systemauslastung von 99% zu kommen.

## Aufgabe 3

Beim ersten fork() wird eine Thread bei der nächsten Zeile gestartet. Da hier nochmal ein fork() ist und wir bereits den Prozess und dessen Kind haben, welche diesen ausführen wollen haben wir danach 2 weitere Kinder, welche return 0 ausführen, zusätzlich zum Elternprozess und dem ersten Thread. Also hat der Elternprozess insgesamt 3 Kindprozesse.

## Aufgabe 4

1. Zu synchronen Interrupts zählen Fälle wie system calls, divide by 0, andere exceptions,...
Asynchrone Interrupts sind ausgelöst duch I/O Geräte, z.B. wenn ein package über das Internet angekommen ist bei der Netzwerkkarte, so wird die Netzwerkkarte ein Signal und dadurch einen Interrupt hervorrufen.

2. APICs verarbeiten ankommende Interrupts bevor sie an die CPU weitergeleitet werden, sie sind gewissermassen ein Verteiler. Interrupts welche durch APICs verarbeitet werden sind stammen von lokalen Geräten, so wie Wärmesensoren oder Timern.

3. IDTs sind Datenstrukturen welche von der CPU benötigt werden um die korrekt auf angekommene Interrupts zu reagieren. Man spricht bei IDTs auch von Interrupt Vector Tables.

4. Interrupt Handler sind Codeblöcke welche aufgerufen werden für Interrupts. Jeder Interrupt Handler Codeblock befasst sich normalerweise mit nur einem spezifischen Interrupt Typ. Interrupt Handler kommen im Code von Gerätetreibern und im Code von Übergängen zwischen User und Kernel mode vor.

5. Im EFLAGS Register werden Status-Informationen des laufenden Prozesses gespeichert.
Im CS Register wird die Speicheradresse des auszuführenden Programmes gespeichert.
Im EIP wird die Speicheradresse des nächsten auszuführenden Befehls gespeichert.

6. Man muss diese Funktion aufrufen:  
    request_irq(unsigned int irq,  
                irqreturn_t (*handler)(int, void *, struct pt_regs *),  
                unsigned long irqflags,  
                const char *devname,  
                void *dev_id))  
    Der Parameter irq ist die Interrupt Nummer.  
    Der Parameter irqreturn_t ist ein Pointer auf die tatsächliche Handlerfunktion, welche den Interrupt verarbeitet.  
    Der Parameter irqflags ist wie der Name schon sagt eine Flag, kann aber auch eine Maske sein.  
    Der Parameter devname ist ein Pointer auf den in ASCII geschriebenen Namen des Gerätes, zu welchem dieser Handler gehört.  
    Der Paramter dev_id wird gebraucht um bei mehreren Geräten, welche über die gleiche Interruptleitung angeschlossen sind zu unterscheiden um welches Gerät es sich tatsächlich handelt.

7. Die "upper half" eines Interrupts bezieht sich auf den ersten Teils der Interrupt Service Routine, welche bloss die minimal notwendigen Funktionen ausführt und die notwendigen Massnahmen, welche für die Behandlung des Interrupts gebraucht werden vorbereitet. In der "bottom half" werden diese vorbereiteten Massnahmen dann ausgeführt.
Die "bottom half" gibt es aufgrund von besserer Performance, da erst währen der "bottom half" alle anderen Interrupts geblockt werden, und somit in dieser Zeit auch keine anderen Interrupts vom Kernel erhalten werden können, bzw. die Geräte welche diese Interrupts gesendet haben sind auch geblockt.

## Aufgabe 5

4. Beim Transponieren von Matrizen werden die Einträge an der Diagonalen gespiegelt. Somit wird die erste Zeile welche z.b. 1,2,3 lautete bei der transponierten Matrix zur ersten Spalte, usw...

Matrix A:

| 1 | 2 | 3 | 4 |  
| 5 | 6 | 7 | 8 |  
| 9 |10|11|12|  
|13|14|15|16|  

Matrix A^T:

|1 |5 | 9 |13|  
|2 |6 |10|14|  
|3 |7 |11|15|  
|4 |8 |12|16|  

row-major von A: 1,2,3,4,5,6,...  
column-major von A^T: 1,2,3,4,5,6...

## Aufgabe 6

1. Stackless Threads sind resourcensparender, schneller, haben einen viel kleineren Overhead, brauchen weniger Codezeilen als gewöhnliche Threads. Stackless Threads reduzieren die in einem Programm benötigte Anzahl an State Machines. Wie der name schon sagt haben Stackless Threads keinen eigenen Stack, sondern sie benutzen den des Elternprozesses. Im Falle von Kontextswitches wird der Stack "rewinded" um die benötigten Daten zu finden.

2. Stackless Threads können weniger als normale Threads. Man kann nicht alles durch Stackless Threads ersetzen.

3. Die Implementation der Stackless Threads ist nicht für eine bestimmte Form des Scheduling geschrieben worden. Da die Stackless Threads auf einem Event getriebenen System aufgebaut sind werden sie immer dann gescheduled wenn der event handler einen dieser aufruft.

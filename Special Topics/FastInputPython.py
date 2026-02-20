from sys import stdin, stdout
x = stdin.readline()
n, f = stdin.readline().split()
lista = [int(i) for i in stdin.readline().split()]
stdout.write(x)

from decimal import *
x = Decimal("135.3252")
getcontext().prec = precision
#Imprimir con notacion no cientifico y sin ceros a la derecha
stdout.write("{:f}".format(decimal).rstrip('0').rstrip('.') + '\n')

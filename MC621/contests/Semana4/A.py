''' Tratamento de números na base 10 com até 10^20 dígitos.'''

sum = 0
t = 1

N, F = input().split()
N = int(N)
F = int(F)

while (N != 0 and F != 0):
    for i in range(N):
        num = int(input())
        sum = sum + num

    print(f'Bill #{t} costs {sum}: each friend should pay {sum//F}')
    print()

    sum = 0
    t = t + 1
    N, F = input().split()
    N = int(N)
    F = int(F)
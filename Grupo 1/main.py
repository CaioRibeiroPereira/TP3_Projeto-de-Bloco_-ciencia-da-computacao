from avl import AVLTree
import time
import random

tree = AVLTree()

dados = [
    ("Algoritmo", "Sequência de passos para resolver um problema"),
    ("Array", "Estrutura de dados indexada"),
    ("API", "Interface de comunicação entre sistemas"),
    ("Banco de Dados", "Sistema de armazenamento"),
    ("Big-O", "Notação de complexidade"),
    ("Bug", "Erro em um programa"),
    ("Cache", "Memória de acesso rápido"),
    ("Classe", "Modelo para criar objetos"),
    ("Compilador", "Traduz código fonte"),
    ("CPU", "Unidade de processamento"),
    ("Framework", "Estrutura de desenvolvimento"),
    ("Função", "Bloco de código reutilizável"),
    ("Git", "Controle de versão"),
    ("Heap", "Estrutura baseada em árvore"),
    ("Hash", "Função de dispersão"),
    ("Interface", "Contrato de implementação"),
    ("JSON", "Formato de dados"),
    ("Kernel", "Núcleo do sistema operacional"),
    ("Lista", "Estrutura sequencial"),
    ("Loop", "Repetição"),
    ("Memória", "Armazenamento de dados"),
    ("Objeto", "Instância de classe"),
    ("Pilha", "LIFO"),
    ("Queue", "FIFO"),
    ("Recursão", "Função que chama a si mesma"),
    ("Servidor", "Fornece serviços"),
    ("Thread", "Execução paralela"),
    ("Token", "Unidade de informação"),
    ("Variável", "Armazena valor"),
    ("Virtualização", "Ambiente virtual")
]


# adiciona mais 1000 termos automaticamente
for i in range(1000):
    dados.append((f"termo{i}", f"descricao {i}"))

# embaralhar (simula caso real)
random.shuffle(dados)

#  INSERÇÃO COM TEMPO 
start = time.time()

for palavra, significado in dados:
    tree.insert(palavra, significado)

end = time.time()

print("Tempo de inserção:", end - start)

#  BUSCA 
print("\nBusca exemplo:")
print("CPU ->", tree.search("CPU"))
print("Algoritmo ->", tree.search("Algoritmo"))

# medir busca
start = time.time()

for _ in range(1000):
    tree.search(f"termo{random.randint(0, 999)}")

end = time.time()

print("Tempo de 1000 buscas:", end - start)

# LISTAGEM 
print("\n Primeiros elementos ordenados:")
for k, v in tree.inorder()[:10]:
    print(k, ":", v)

#  INFORMAÇÕES 
print("\n Altura:", tree.get_height_tree())
print("Total:", tree.get_size())

# REMOÇÃO
start = time.time()

for i in range(100):
    tree.delete(f"termo{i}")

end = time.time()

print("\nTempo de 100 remoções:", end - start)

print("\nTotal após remoção:", tree.get_size())
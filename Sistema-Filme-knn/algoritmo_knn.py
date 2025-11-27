import sys
import numpy as np
import pandas as pd

# Carregar dataset
dados = pd.read_csv("/home/marciohenrique/UFS/ML-Algoritmos/Dados_Filmes.csv")
caracteristicas = ["Violência", "Romance", "Ação", "Comédia"]

# Distância Euclidiana
def distancia_euclidiana(p1, p2):
    return np.sqrt(np.sum((p1 - p2) ** 2))

# KNN manual
def knn_manual(df, novo_ponto, k=3):
    distancias = []
    for i, row in df.iterrows():
        ponto = row[caracteristicas].values
        dist = distancia_euclidiana(ponto, novo_ponto)
        distancias.append((row["Filmes"], dist))
    distancias.sort(key=lambda x: x[1])
    return distancias[:k]

# Receber argumentos do C++
if len(sys.argv) != 5:
    print("Informe os 4 valores de características: Violência, Romance, Ação, Comédia")
    sys.exit(1)

violencia = float(sys.argv[1])
comedia   = float(sys.argv[2])
romance   = float(sys.argv[3])
acao      = float(sys.argv[4])

novo_ponto = np.array([violencia, romance, acao, comedia])

# Chamar KNN
recomendados = knn_manual(dados, novo_ponto, k=3)

# Imprimir resultados para o C++ capturar
for filme, dist in recomendados:
    print(filme)

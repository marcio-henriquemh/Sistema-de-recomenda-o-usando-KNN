#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <stdlib.h>

using namespace std;

class Filme {
public:
    int violencia;
    int comedia;
    int romance;
    int acao;
    string nome;
};

int main() {
    vector<Filme> filmes;
    int opcao;

    do {
        system("clear");
        cout << "1 - Cadastrar filme\n";
        cout << "2 - Listar filmes cadastrados\n";
        cout << "3 - Recomendar filme\n";
        cout << "0 - Sair\n";
        cout << "Escolha uma opção: ";
        cin >> opcao;

        switch (opcao) {
        case 1: {
            Filme f;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Informe o nome do filme: ";
            getline(cin, f.nome);
            cout << "Nível de violência (0-10): ";
            cin >> f.violencia;
            cout << "Nível de comédia (0-10): ";
            cin >> f.comedia;
            cout << "Nível de romance (0-10): ";
            cin >> f.romance;
            cout << "Nível de ação (0-10): ";
            cin >> f.acao;
            filmes.push_back(f);
            break;
        }

        case 2: {
            system("clear||cls");
            cout << "===== LISTA DE FILMES =====\n";
            if (filmes.empty()) {
                cout << "Nenhum filme cadastrado.\n";
                cin.ignore();
                cin.get();
                break;
            }
            for (const auto &f : filmes) {
                cout << "Filme: " << f.nome << endl;
                cout << "Violência: " << f.violencia << endl;
                cout << "Comédia: " << f.comedia << endl;
                cout << "Romance: " << f.romance << endl;
                cout << "Ação: " << f.acao << endl;
                cout << "-------------------------\n";
            }
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
            break;
        }

        case 3: {
            if (filmes.empty()) {
                cout << "Nenhum filme cadastrado para recomendação.\n";
                cin.ignore();
                cin.get();
                break;
            }

            // Escolher filme de referência
            cout << "Escolha um filme para recomendação (0 a " << filmes.size() - 1 << "):\n";
            for (size_t i = 0; i < filmes.size(); i++) {
                cout << i << " - " << filmes[i].nome << endl;
            }
            int idx;
            cin >> idx;
            if (idx < 0 || idx >= filmes.size()) {
                cout << "Índice inválido!\n";
                cin.ignore();
                cin.get();
                break;
            }

            Filme &f = filmes[idx];

            // Montar comando com caminho absoluto do Python
            string comando = "python3 /home/marciohenrique/UFS/ML-Algoritmos/Sistema-Filme-knn/algoritmo_knn.py " +
                             to_string(f.violencia) + " " +
                             to_string(f.comedia) + " " +
                             to_string(f.romance) + " " +
                             to_string(f.acao);

            FILE *pipe = popen(comando.c_str(), "r");
            if (!pipe) {
                cout << "Erro ao executar Python!\n";
                break;
            }

            char buffer[256];
            cout << "\nFilmes recomendados:\n";
            while (fgets(buffer, sizeof(buffer), pipe) != NULL) {
                cout << buffer;
            }

            pclose(pipe);
            cout << "\nPressione Enter para continuar...";
            cin.ignore();
            cin.get();
            break;
        }

        default:
            break;
        }

    } while (opcao != 0);

    return 0;
}

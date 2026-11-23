#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

// Critérios de Contagem: 
// -> Linhas: std::getline(arquivo,linha). Conta apenas as linhas lidas.
// -> Palavras: separadas por espaços em branco. std::istringstream.
// -> Caracteres: pega o length() de cada palavra, ignorando os espaços e quebras de linha.

void  lerArquivo(const std::string& nomeArquivo, int& totalLinhas, int& totalPalavras, int& totalCaracteres){
    std::ifstream arquivo(nomeArquivo);

    if(!arquivo.is_open()){
        std::cerr << "Erro: Nao foi possivel abrir o arquivo '" << nomeArquivo << "'\n";
        return;
    }

    std::string linha;
    int linhasArquivo = 0;
    int palavrasArquivo = 0;
    int caracteresArquivo = 0;

    while (std::getline(arquivo, linha)){
        if (linha.find("#ERRO#") != std::string::npos){
            std::cerr << "\nSequencia #ERRO# encontrada em '" << nomeArquivo << "'.\n Processamento interrompido.\n";
            return;
        }

        linhasArquivo++;

        std::istringstream streamLinha(linha);
        std::string palavra;
        while (streamLinha >> palavra){
            palavrasArquivo++;
            caracteresArquivo += palavra.length();
        }
    }
    
        if (arquivo.bad() || (arquivo.fail() && !arquivo.eof())) {
        std::cerr << "Erro de leitura no arquivo '" << nomeArquivo << "'.\n";
        return;
    }

    // Resultados individuais de cada arquivo
    //Resultados individuais de cada arquivo
    std::cout <<"\n Arquivo lido: " << nomeArquivo << "\n"
              <<"-Linhas: " << linhasArquivo << "\n"
              <<"-Palavras: " << palavrasArquivo << "\n"
              << "-Caracteres: " << caracteresArquivo << "\n";

    //Adiciona nos resultados totais
    totalLinhas += linhasArquivo;
    totalPalavras += palavrasArquivo;
    totalCaracteres += caracteresArquivo;

}

int main(int argc , char* argv[]){
    if(argc < 2){
        std::cerr << "Erro: Informe os arquivos de teste.\n ";
        return 1;
    }

    int totalLinhas = 0, totalPalavras = 0, totalCaracteres = 0;

    std::cout << "\n---Processamento de arquivos (C++/ RAII)---\n\n";
    
    for(int i= 1; i < argc; ++i){
        lerArquivo(argv[i],totalLinhas, totalPalavras, totalCaracteres);
    }

    std::cout << "\n---Totais Acumulados (arquivos processados com sucesso)\n "
              << "Total de Linhas: " << totalLinhas << "\n"
              << "Total de Palavras: " << totalPalavras << "\n"
              << "Total de Caracteres: " <<totalCaracteres << "\n";
            
    return 0;
}
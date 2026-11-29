# Gerenciamento de Recursos: C++ vs Java

Trabalho prático da disciplina de Conceitos de Linguagens de Programação da UFPel.

**Integrantes:** Henrique dos Reis, Júlia Carvalho da Costa e Luísa Carvalho Bohm.

## Objetivo

Estudar o princípio Resource Acquisition Is Initialization (RAII) em C++ e compará-lo ao gerenciamento de recursos com `try-with-resources` em Java. As duas implementações processam arquivos de texto e apresentam as contagens individuais e os totais dos arquivos lidos com sucesso.

## Estrutura do repositório

- `cpp/src.cpp` — implementação em C++.
- `JAVA/src/ProcessadorArquivos.java` — implementação em Java.
- `Testes/` — arquivos utilizados nos testes das duas linguagens.
- `Relatorio.pdf` — estudo conceitual, descrição das implementações, testes e análise comparativa.

## Funcionamento

Os programas recebem os caminhos dos arquivos pela linha de comando e processam um arquivo por vez. Cada linha lida conta como uma linha, inclusive se estiver em branco. As palavras são separadas por espaços em branco ou tabulações. O campo “Caracteres” soma os bytes UTF-8 das palavras, incluindo a pontuação e excluindo os separadores.

Se ocorrer uma falha de abertura ou leitura, ou se uma linha contiver `#ERRO#`, o programa informa o problema e segue para o próximo arquivo. As contagens parciais do arquivo interrompido ficam fora dos totais.

Em C++, o destrutor do `std::ifstream` fecha o arquivo quando a função termina. Em Java, o `try-with-resources` fecha o `BufferedReader` na saída do bloco. Ambos os mecanismos também se aplicam ao retorno antecipado.

## Compilação

Abra o PowerShell na raiz do repositório, onde ficam as pastas `cpp`, `JAVA` e `Testes`.

**C++ — g++ com suporte a C++17**

    g++ -std=c++17 -Wall -Wextra .\cpp\src.cpp -o .\processador.exe

**Java — JDK 11 ou superior**

    javac -encoding UTF-8 .\JAVA\src\ProcessadorArquivos.java

## Execução dos testes

Em cada teste, o primeiro comando executa o C++ e o segundo executa o Java.

**T1 — Um arquivo válido**

    .\processador.exe Testes/t1_valido.txt
    java -cp JAVA/src ProcessadorArquivos Testes/t1_valido.txt

**T2 — Dois arquivos válidos**

    .\processador.exe Testes/t1_valido.txt Testes/t2_valido.txt
    java -cp JAVA/src ProcessadorArquivos Testes/t1_valido.txt Testes/t2_valido.txt

**T3 — Arquivo inexistente**

Para reproduzir a falha de abertura, mantenha `Testes/inexistente.txt` ausente.

    .\processador.exe Testes/inexistente.txt
    java -cp JAVA/src ProcessadorArquivos Testes/inexistente.txt

**T4 — Arquivo contendo `#ERRO#`**

    .\processador.exe Testes/t4_erro.txt
    java -cp JAVA/src ProcessadorArquivos Testes/t4_erro.txt

**T5 — Erro em arquivo intermediário**

    .\processador.exe Testes/t1_valido.txt Testes/t4_erro.txt Testes/t2_valido.txt Testes/t6_vazio.txt
    java -cp JAVA/src ProcessadorArquivos Testes/t1_valido.txt Testes/t4_erro.txt Testes/t2_valido.txt Testes/t6_vazio.txt

**T6 — Arquivo vazio**

O arquivo `Testes/t6_vazio.txt` deve ter zero bytes.

    .\processador.exe Testes/t6_vazio.txt
    java -cp JAVA/src ProcessadorArquivos Testes/t6_vazio.txt

## Resultados observados

| Teste | Resultado em C++ e Java | Linhas | Palavras | Bytes UTF-8 |
|---|---|---:|---:|---:|
| T1 | Arquivo válido processado | 1 | 3 | 15 |
| T2 | Contagens dos dois arquivos somadas | 3 | 17 | 92 |
| T3 | Erro de abertura informado | 0 | 0 | 0 |
| T4 | Leitura interrompida e contagem parcial descartada | 0 | 0 | 0 |
| T5 | Processamento continuou após o erro intermediário | 3 | 17 | 92 |
| T6 | Arquivo vazio lido com sucesso | 0 | 0 | 0 |
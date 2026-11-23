
    import java.io.BufferedReader;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.InvalidPathException;
import java.nio.file.Path;
import java.util.StringTokenizer;

    public class ProcessadorArquivos {

        private static class Contagem {
            long linhas;
            long palavras;
            long caracteres;

            void somar(Contagem outra) {
                linhas += outra.linhas;
                palavras += outra.palavras;
                caracteres += outra.caracteres;
            }
        }

        private static void lerArquivo(String nomeArquivo, Contagem totais) {
            BufferedReader arquivo;
            try {
                arquivo = Files.newBufferedReader(
                        Path.of(nomeArquivo), StandardCharsets.UTF_8
                );
            } catch (IOException | InvalidPathException e) {
                System.err.println("Erro ao abrir '" + nomeArquivo + "': " + e.getMessage());
                return;
            }

            Contagem local = new Contagem();

            try (arquivo) {
                String linha;
                while ((linha = arquivo.readLine()) != null) {
                    if (linha.contains("#ERRO#")) {
                        System.err.println("Sequência #ERRO# encontrada em '"
                                + nomeArquivo + "'. Processamento interrompido.");
                        return;
                    }

                    local.linhas++;
                    StringTokenizer palavras = new StringTokenizer(linha, " \t\r\n\f\013");
                    while (palavras.hasMoreTokens()) {
                        String palavra = palavras.nextToken();
                        local.palavras++;
                        local.caracteres += palavra.getBytes(StandardCharsets.UTF_8).length;
                    }
                }
            } catch (IOException e) {
                System.err.println("Erro ao ler ou fechar '" + nomeArquivo + "': "
                        + e.getMessage());
                return;
            }

            totais.somar(local);
            System.out.println("Arquivo lido: " + nomeArquivo);
            System.out.println("Linhas: " + local.linhas);
            System.out.println("Palavras: " + local.palavras);
            System.out.println("Caracteres: " + local.caracteres);
        }

        public static void main(String[] args) {
            if (args.length == 0) {
                System.err.println("Informe pelo menos um arquivo de entrada.");
                System.exit(1);
            }

            Contagem totais = new Contagem();
            for (String nomeArquivo : args) {
                lerArquivo(nomeArquivo, totais);
            }

            System.out.println("\nTotais dos arquivos processados com sucesso");
            System.out.println("Linhas: " + totais.linhas);
            System.out.println("Palavras: " + totais.palavras);
            System.out.println("Caracteres: " + totais.caracteres);
        }
    }

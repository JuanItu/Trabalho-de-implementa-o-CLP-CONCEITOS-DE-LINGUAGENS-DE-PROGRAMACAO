import java.io.*;
import java.nio.charset.StandardCharsets;
import java.nio.file.*;

public class Contador {
    record Resultado(long linhas, long palavras, long chars) {}

    static Resultado processar(String nome) throws IOException {
        long l = 0, p = 0, c = 0;
        try (BufferedReader br = Files.newBufferedReader(Path.of(nome), StandardCharsets.UTF_8)) {
            String linha;
            while ((linha = br.readLine()) != null) {
                if (linha.contains("#ERRO#"))
                    throw new IOException("#ERRO# encontrado em " + nome);  // close() automático
                l++;
                c += linha.length();
                String t = linha.trim();
                if (!t.isEmpty()) p += t.split("\\s+").length;
            }
        }   // close() chamado aqui
        return new Resultado(l, p, c);
    }

    public static void main(String[] args) {
        long tl = 0, tp = 0, tc = 0;
        for (String nome : args) {
            try {
                Resultado r = processar(nome);
                System.out.printf("%s: %d linhas, %d palavras, %d caracteres%n", nome, r.linhas(), r.palavras(), r.chars());
                tl += r.linhas(); tp += r.palavras(); tc += r.chars();
            } catch (IOException e) {
                System.err.println("ERRO: " + nome + " (" + e.getClass().getSimpleName() + ": " + e.getMessage() + ")");
            }
        }
        System.out.printf("TOTAL: %d linhas, %d palavras, %d caracteres%n", tl, tp, tc);
    }
}
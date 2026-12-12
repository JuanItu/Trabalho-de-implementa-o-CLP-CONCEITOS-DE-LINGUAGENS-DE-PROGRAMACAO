# Gerenciamento determinístico de recursos: RAII (C++) vs try-with-resources (Java)

Trabalho de Conceitos de Linguagens de Programação (UFPel).

Integrantes: Jean Barros Correa, Juan Ignacio Iturralde Pereira

## Descrição

Aplicação que recebe arquivos de texto por linha de comando e imprime, para cada um,
a quantidade de linhas, palavras e caracteres, mais o total acumulado dos arquivos
processados com sucesso. Implementada em C++ (RAII com `std::ifstream`) e em Java
(`try-with-resources`).

## Critérios de contagem (iguais nas duas linguagens)

- **Linhas:** número de linhas lidas por `getline` / `readLine`. Arquivo vazio tem 0.
- **Palavras:** sequências separadas por espaço em branco. Linhas vazias não contam palavras.
- **Caracteres:** caracteres de cada linha, sem contar o terminador de linha.
- **#ERRO#:** se uma linha contém `#ERRO#`, o processamento do arquivo é interrompido,
  o erro é informado e o arquivo não entra nos totais.
- Os arquivos de teste usam apenas ASCII, pois C++ conta bytes e Java conta caracteres UTF-16.

## Estrutura

```
cpp/contador.cpp        implementação C++
java/Contador.java      implementação Java
testes/                 arquivos de teste e resultados.txt
rodar_testes.ps1        executa T1 a T6 nas duas implementações
relatorio.pdf           relatório do trabalho
```

## Compilação e execução

Requisitos: g++ com suporte a C++17 e JDK 17 ou superior.

C++:
```
g++ -std=c++17 -Wall -o cpp/contador cpp/contador.cpp
./cpp/contador testes/valido1.txt testes/valido2.txt
```
(no Windows use `.\cpp\contador.exe`)

Java:
```
javac -d java/out java/Contador.java
java -cp java/out Contador testes/valido1.txt testes/valido2.txt
```

## Testes

| Teste | Situação | Arquivos |
|-------|----------|----------|
| T1 | Um arquivo válido | valido1.txt |
| T2 | Múltiplos arquivos válidos | valido1, valido2, valido3 |
| T3 | Arquivo inexistente | inexistente.txt (ausente de propósito) |
| T4 | Arquivo com #ERRO# | com_erro.txt |
| T5 | Erro em arquivo intermediário | valido1, com_erro, valido2 |
| T6 | Arquivo vazio | vazio.txt |

Para executar todos (PowerShell):
```
powershell -ExecutionPolicy Bypass -File .\rodar_testes.ps1
```
A saída de referência está em `testes/resultados.txt`.

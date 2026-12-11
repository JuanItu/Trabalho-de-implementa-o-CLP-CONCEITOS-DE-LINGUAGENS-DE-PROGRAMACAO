$casos = [ordered]@{
  "T1" = "testes\valido1.txt"
  "T2" = "testes\valido1.txt testes\valido2.txt testes\valido3.txt"
  "T3" = "testes\inexistente.txt"
  "T4" = "testes\com_erro.txt"
  "T5" = "testes\valido1.txt testes\com_erro.txt testes\valido2.txt"
  "T6" = "testes\vazio.txt"
}
foreach ($t in $casos.Keys) {
  $arquivos = $casos[$t]
  "=== $t ($arquivos) ==="
  "--- C++ ---"
  cmd /c ".\cpp\contador.exe $arquivos 2>&1"
  "--- Java ---"
  cmd /c "java -cp java\out Contador $arquivos 2>&1"
  ""
}
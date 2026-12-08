set -e
A=build/app_teste.txt
R=build/app_invalido.txt
rm -f "$A"
printf '1\n1\nA\nArtista A\n10\n0\n' | ./build/miniplayer "$A" >/dev/null
grep -qx '1;A;Artista A;10' "$A"
printf 'lixo\n' > "$R"
saida=$(printf '4\n1\n12\n%s\n5\n0\n' "$R" | ./build/miniplayer "$A")
echo "$saida" | grep -q 'Sessão mantida'
echo "$saida" | grep -q 'Tocando: \[1\] A'
grep -qx '1;A;Artista A;10' "$A"

printf '0\n' | ./build/miniplayer "$R" >/dev/null
grep -qx 'lixo' "$R"

rm -f "$A"
saida=$(printf '2\n5\n7\n8\n9\n10\nabc\n4\n1\n1\nx\n0\n' | ./build/miniplayer "$A")
for msg in 'Biblioteca vazia' 'Nada tocando' 'Fila vazia' 'Não há próxima' \
    'Não há anterior' 'Não há como avançar' 'Opção inválida' \
    'Posição inexistente' 'Número inválido'; do
    echo "$saida" | grep -q "$msg"
done
test ! -s "$A"
printf '7;A;X;1\n7;B;Y;2\n' > "$A"
saida=$(printf '3\n7\n0\n' | ./build/miniplayer "$A")
echo "$saida" | grep -q '1) \[7\] A'
echo "$saida" | grep -q '2) \[7\] B'
rm -f "$A" "$R"
echo "M11 (próprio): aplicação OK."
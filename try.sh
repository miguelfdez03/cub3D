cd /home/miguel/Escritorio/github/cub3D && \
echo '================ ROOT maps (repositorio) ================' && \
for f in maps/*.cub; do
  echo
  echo "---- $f ----"
  timeout 1 ./cub3D "$f"
  echo "[exit:$?]"
done && \
echo && \
echo '================ ZIP suite: BAD maps =====================' && \
cd /home/miguel/Escritorio/github/cub3D/maps && \
for f in maps/bad/*.cub; do
  echo
  echo "---- $f ----"
  timeout 1 ../cub3D "$f"
  echo "[exit:$?]"
done && \
echo && \
echo '================ ZIP suite: GOOD maps ====================' && \
for f in maps/good/*.cub; do
  echo
  echo "---- $f ----"
  timeout 1 ../cub3D "$f"
  echo "[exit:$?]"
done
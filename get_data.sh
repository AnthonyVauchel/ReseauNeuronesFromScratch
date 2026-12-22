URL=https://raw.githubusercontent.com/fgnt/mnist/master
FILES="train-images-idx3-ubyte train-labels-idx1-ubyte t10k-images-idx3-ubyte t10k-labels-idx1-ubyte"

mkdir -p data
for f in $FILES; do
    #Ne retélécharge pas si le fichier existe déjà
    if [ ! -f "data/$f" ]; then
        wget -q "$URL/$f.gz" -O "data/$f.gz"
        #Extraction
        gunzip "data/$f.gz"
    fi
done
echo "fichiers prêts"
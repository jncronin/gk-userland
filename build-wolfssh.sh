mkdir -p build-wolfssl-gk
cd build-wolfssl-gk
../wolfssl-5.9.4/configure --enable-ssh --enable-wolfssh --enable-curve25519 --enable-mlkem --enable-mldsa --disable-shared --host=aarch64-none-gkos --prefix=$SYSROOT/usr
make install
cd ..

mkdir -p build-wolfssh-gk
cd build-wolfssh-gk
../wolfssh-1.6.0/configure --enable-scp --enable-sftp --disable-shared --host=aarch64-none-gkos --prefix=$SYSROOT/usr
make install
cd ..


openssl genrsa -out wolfssh-scripts/keys/server-key-rsa.pem
openssl pkey -in wolfssh-scripts/wolfssh/keys/server-key-rsa.pem -outform DER -out wolfssh-scripts/wolfssh/keys/server-key-rsa.der

openssl genpkey -algorithm EC -pkeyopt ec_paramgen_curve:secp521r1 -out wolfssh-scripts/wolfssh/keys/server-key-ecc-521.pem
openssl pkey -in wolfssh-scripts/wolfssh/keys/server-key-ecc-521.pem -outform DER -out wolfssh-scripts/wolfssh/keys/server-key-ecc-521.der

openssl genpkey -algorithm EC -pkeyopt ec_paramgen_curve:prime256v1 -out wolfssh-scripts/wolfssh/keys/server-key-ecc.pem
openssl pkey -in wolfssh-scripts/wolfssh/keys/server-key-ecc.pem -outform DER -out wolfssh-scripts/wolfssh/keys/server-key-ecc.der



# libressl/openssh build
mkdir -p build-libressl-gk
cd build-libressl-gk
cmake $CMAKE_OPTS -S ../libressl-4.4.1 -B . -DLIBRESSL_APPS=OFF -DLIBRESSL_TESTS=OFF
make -j16 install
cd ..


# openssl build
../openssl-4.1.0/Configure linux-aarch64 no-shared no-pinshared no-module no-tests no-apps --cross-compile-prefix=aarch64-none-gkos- --openssldir=/openssl --prefix=/usr
make -j16
make INSTALL_EXPORTERS_PKGCONFIG="" INSTALL_EXPORTERS_CMAKE="" DESTDIR="$SYSROOT" install

# libssh build
cmake $CMAKE_OPTS -DHAVE_MEMSET_EXPLICIT=OFF -S ../libssh-0.12.2 -B .

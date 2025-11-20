# instala Conan (uma única vez)
pip install conan

# compila e roda
echo '<root>Hello Expat</root>' > exemplo.xml
make rebuild
make run ARGS=exemplo.xml

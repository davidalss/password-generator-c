# Gerador de Senhas em C (CLI)

Gerador de senhas personalizável escrito em **C11** para linha de comando (CLI). Permite escolher o tamanho da senha (de 4 a 128 caracteres) e combinar letras minúsculas, maiúsculas, números e caracteres especiais — garantindo ao menos um caractere de cada categoria selecionada com embaralhamento Fisher-Yates e avaliação automática do nível de segurança.

## Funcionalidades

- Tamanho configurável entre **4 e 128 caracteres**
- Seleção independente de categorias:
  - Letras minúsculas (`a-z`)
  - Letras maiúsculas (`A-Z`)
  - Números (`0-9`)
  - Caracteres especiais (`!@#$%&*`)
- Garantia de inclusão de ao menos um caractere de cada categoria selecionada
- Embaralhamento uniforme com algoritmo **Fisher-Yates**
- Validação de entradas no terminal e classificação do nível de segurança (*Fraca*, *Média*, *Forte*, *Muito forte*)

## Como compilar e executar

### Linux / macOS
```bash
git clone https://github.com/davidalss/password-generator-c.git
cd password-generator-c
make
./gerador
```

### Windows (MinGW / GCC)
```powershell
git clone https://github.com/davidalss/password-generator-c.git
cd password-generator-c
gcc -Wall -Wextra -std=c11 -O2 main.c -o gerador.exe
.\gerador.exe
```

## Exemplo de uso

```text
=====================================
   Gerador de Senhas em C - CLI
=====================================

Informe o tamanho da senha (4 a 128): 16
Incluir letras minusculas? (1 = sim / 0 = nao): 1
Incluir letras maiusculas? (1 = sim / 0 = nao): 1
Incluir numeros? (1 = sim / 0 = nao): 1
Incluir caracteres especiais (!@#$%&*)? (1 = sim / 0 = nao): 1

Senha gerada: K9$mPq2@vLx7#Rn4
Nivel de seguranca: Muito forte
```

## Autor

**David Pedro** — [@davidalss](https://github.com/davidalss)

## Licença

Distribuído sob a licença MIT.

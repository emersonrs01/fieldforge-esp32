# Como contribuir

O material próprio do projeto é licenciado sob MIT, com autoria de Emerson da Rocha. Ao contribuir, confirme autoria e compatibilidade das permissões dos materiais enviados com a [licença do projeto](LICENSE). Não copie firmware ou CAD de terceiros sem identificar origem e licença.

Abra uma issue descrevendo placa, pinagem, alimentação, passos para reproduzir e resultado esperado/observado. Retire senhas, tokens e identificadores locais desnecessários dos logs. Em alterações de hardware, anexe esquema, valores e medições; um render não substitui teste físico.

Para mudanças de lógica:

```sh
python tests/run_native.py
pio run -e esp32dev
```

Para exemplos, compile a pasta alterada com `pio run -d examples/NOME`. Para CAD, forneça o SCAD editável e regenere/audite o STL; mantenha medidas ainda não confirmadas claramente identificadas.

Pull requests devem explicar problema, mudança e validação. Preserve as regras dos modos salvo proposta explícita. Não disfarce falhas elétricas ignorando um segundo botão no software. Informe quando uma conclusão veio de simulação e quando houve teste na placa.

---
name: publicar
description: Envia as mudanças para o fork no GitHub com segurança. Use só quando o dono pedir commit ou push.
---

# Publicar

1. Só com pedido do dono, e só para `huddmax/mrboom-libretro`. Nada vai para o projeto original.
2. `git fetch origin`. Se houver commits novos lá, olhe antes de juntar. Nunca use force push.
3. Confira o que vai, abrindo cada imagem nova: nunca fotos originais de pessoas, só as
   animações necessárias. Sem e-mails, senhas ou caminhos pessoais.
4. `screens.zip` contém arquivos grandes: se o push falhar pelo tamanho, use
   `git -c http.postBuffer=52428800 push origin master`.
5. Faça o commit com o e-mail `noreply` do GitHub e uma mensagem em português dizendo o motivo.
6. Confirme que o commit do GitHub é o mesmo do computador.

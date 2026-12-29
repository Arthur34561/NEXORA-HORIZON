# NEXORA: HORIZON — casas de NPCs e streaming por distância

## Modelo de propriedade
- Cada instância de `AHorizonResidentialHouse` representa uma residência e guarda `HouseId`, `OwnerNPCId` e `OwnerNPCName`.
- Uma casa aceita um único identificador de proprietário. O sistema de NPC deve guardar o mesmo `HouseId` no registro do morador para manter a associação nos dois sentidos.
- Os identificadores devem ser únicos no futuro registro central de NPCs e casas. A validação global de duplicatas e a persistência em save game ainda precisam ser conectadas ao sistema de população.

## Carregamento do interior
- A casa mantém apenas sua representação exterior enquanto o jogador está longe.
- O ator `AHorizonHouseInterior` é criado quando o jogador entra no raio de 1.800 cm (18 m).
- O interior é destruído quando o jogador passa de 2.200 cm (22 m), criando uma margem para evitar carregamento/descarregamento repetido na borda.
- O interior atual é um cômodo demonstrativo feito com instâncias de cubos: piso, paredes, teto e móveis simples. Ainda não é um interior artístico final nem uma planta variada por família.

## Qualidade progressiva
- Perto (até 25 m): exterior, detalhes médios e detalhes próximos.
- Média distância (25–60 m): exterior e detalhes médios.
- Longe (acima de 60 m): apenas a forma exterior simplificada.
- As distâncias são configuráveis por instância no editor e usam centímetros da Unreal.
- A redução atual alterna grupos de geometria; não troca materiais/texturas por mip ou malhas de baixa resolução. O próximo passo de produção é criar meshes LOD/Nanite adequadas ao alvo e validar HLOD/World Partition conforme a escala do mapa.

## Limitações e integração pendente
- Esta entrega fornece os atores-base de casa e interior. Ainda não existe um sistema de população que crie um NPC para cada casa, distribua moradores, garanta unicidade global, salve relações em SaveGame ou faça streaming em massa por células.
- As casas precisam ser colocadas/spawnadas no mundo e receber seus IDs de proprietário pelo futuro gerenciador de NPCs.
- O interior demonstrativo não tem portas interativas, navegação de NPC, iluminação artística, áudio ou decoração procedural.
- Cada casa atualiza sua distância no Tick. Para milhares de residências, migrar a avaliação para um gerenciador espacial por células/intervalos e limitar a frequência de atualização.
- O projeto ainda precisa ser compilado no Unreal Engine 5.4 e testado em PC e Android. O preflight do GitHub é estático e não confirma compilação, streaming real ou FPS.

## Parâmetros iniciais
| Sistema | Distância |
|---|---:|
| Carregar interior | 18 m |
| Descarregar interior | 22 m |
| Detalhe próximo | 25 m |
| Detalhe médio | 60 m |

/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000d892 FUN_1000d892
 * Signature and identifiers may be inferred. Body: 1000d892-1000d9ac
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_1000d892(int param_1,uint *param_2)

{
  uint *puVar1;
  undefined *puVar2;
  uint *puVar3;
  size_t sVar4;
  uint *puVar5;
  int iVar6;
  uint local_a8 [33];
  undefined4 local_24 [2];
  undefined4 local_1c;
  uint local_18;
  ushort local_14 [4];
  undefined4 *local_c;
  undefined4 local_8;
  
  puVar3 = FUN_1000da66(param_2,local_a8,(undefined4 *)local_14,&local_1c);
  if (puVar3 != (uint *)0x0) {
    sVar4 = _strlen((char *)local_a8);
    puVar3 = _malloc(sVar4 + 1);
    if (puVar3 != (uint *)0x0) {
      puVar1 = (uint *)(&DAT_100ded60 + param_1 * 4);
      puVar2 = (undefined *)(&DAT_100211f4)[param_1 * 3];
      local_18 = *puVar1;
      local_c = (undefined4 *)(&DAT_100deda0 + param_1 * 6);
      FUN_1000cc90(local_24,local_c,6);
      local_8 = DAT_100ded78;
      puVar5 = FUN_1000b680(puVar3,local_a8);
      (&DAT_100211f4)[param_1 * 3] = puVar5;
      *puVar1 = (uint)local_14[0];
      FUN_1000cc90(local_c,(undefined4 *)local_14,6);
      if (param_1 == 2) {
        DAT_100ded78 = local_1c;
      }
      if (param_1 == 1) {
        _DAT_100ded7c = local_1c;
      }
      iVar6 = (**(code **)(&DAT_100211f8 + param_1 * 0xc))();
      if (iVar6 == 0) {
        if (puVar2 != &DAT_100210e0) {
          FUN_10007370(puVar2);
        }
        return (&DAT_100211f4)[param_1 * 3];
      }
      (&DAT_100211f4)[param_1 * 3] = puVar2;
      FUN_10007370((undefined *)puVar3);
      *puVar1 = local_18;
      DAT_100ded78 = local_8;
    }
  }
  return 0;
}


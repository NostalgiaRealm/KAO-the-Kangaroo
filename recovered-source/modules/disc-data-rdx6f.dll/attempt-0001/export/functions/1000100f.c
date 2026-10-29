/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000100f thunk_FUN_10001e70
 * Signature and identifiers may be inferred. Body: 1000100f-10001013
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10001e70(undefined4 param_1,uint param_2)

{
  int iVar1;
  undefined4 *puVar2;
  undefined4 uStack_8c;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 uStack_6c;
  undefined4 uStack_68;
  undefined4 auStack_64 [14];
  uint uStack_2c;
  uint uStack_14;
  uint uStack_c;
  
  puVar2 = auStack_64;
  for (iVar1 = 0x19; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  auStack_64[0] = 100;
  uStack_8c = 0x10001eae;
  uStack_14 = thunk_FUN_10002070(param_2 >> 0x10 & 0xff,param_2 >> 8 & 0xff,param_2 & 0xff);
  uStack_6c = DAT_10025cc0;
  uStack_74 = 0;
  uStack_70 = 0;
  uStack_68 = param_1;
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&uStack_74);
  uStack_2c = thunk_FUN_10002070(uStack_c >> 0x10 & 0xff,uStack_c >> 8 & 0xff,uStack_c & 0xff);
  uStack_8c = 0;
  (**(code **)(*DAT_100bed40 + 0x14))(DAT_100bed40,&uStack_8c,0,0,0x1000400,&stack0xffffff84);
  return;
}


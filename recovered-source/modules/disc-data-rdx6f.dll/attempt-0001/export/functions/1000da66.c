/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000da66 FUN_1000da66
 * Signature and identifiers may be inferred. Body: 1000da66-1000db7d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * __cdecl FUN_1000da66(uint *param_1,uint *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  uint *puVar2;
  uint local_8c [34];
  
  if (param_1 == (uint *)0x0) {
LAB_1000db0c:
    puVar2 = (uint *)0x0;
  }
  else {
    if (((char)*param_1 == 'C') && (*(char *)((int)param_1 + 1) == '\0')) {
      *(undefined1 *)((int)param_2 + 1) = 0;
      *(undefined1 *)param_2 = 0x43;
      if (param_3 != (undefined4 *)0x0) {
        *(undefined2 *)param_3 = 0;
        *(undefined2 *)((int)param_3 + 2) = 0;
        *(undefined2 *)(param_3 + 1) = 0;
      }
      if (param_4 == (undefined4 *)0x0) {
        return param_2;
      }
      *param_4 = 0;
      return param_2;
    }
    iVar1 = _strcmp(&DAT_10021168,(char *)param_1);
    if ((iVar1 != 0) && (iVar1 = _strcmp(&DAT_100210e4,(char *)param_1), iVar1 != 0)) {
      puVar2 = param_1;
      iVar1 = FUN_1000dba6((char *)local_8c,(byte *)param_1);
      if ((iVar1 != 0) ||
         (iVar1 = FUN_1000fcda(puVar2,(char *)local_8c,(undefined2 *)&DAT_100ded54,(int)local_8c),
         iVar1 == 0)) goto LAB_1000db0c;
      _DAT_100ded5c = (uint)DAT_100ded58;
      FUN_1000dc72((uint *)&DAT_10021168,local_8c);
      if ((char)*param_1 == '\0') {
        param_1 = (uint *)&DAT_10021168;
      }
      FUN_1000b680((uint *)&DAT_100210e4,param_1);
    }
    if (param_3 != (undefined4 *)0x0) {
      FUN_1000cc90(param_3,(undefined4 *)&DAT_100ded54,6);
    }
    if (param_4 != (undefined4 *)0x0) {
      FUN_1000cc90(param_4,(undefined4 *)&DAT_100ded5c,4);
    }
    FUN_1000b680(param_2,(uint *)&DAT_10021168);
    puVar2 = (uint *)&DAT_10021168;
  }
  return puVar2;
}


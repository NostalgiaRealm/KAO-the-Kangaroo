/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000dad6 FUN_1000dad6
 * Signature and identifiers may be inferred. Body: 1000dad6-1000dbed
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint * __cdecl FUN_1000dad6(uint *param_1,uint *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  uint *puVar2;
  uint local_8c [34];
  
  if (param_1 == (uint *)0x0) {
LAB_1000db7c:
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
      iVar1 = FUN_1000dc16((char *)local_8c,(byte *)param_1);
      if ((iVar1 != 0) ||
         (iVar1 = FUN_1000fd4a(puVar2,(char *)local_8c,(undefined2 *)&DAT_100ded4c,(int)local_8c),
         iVar1 == 0)) goto LAB_1000db7c;
      _DAT_100ded54 = (uint)DAT_100ded50;
      FUN_1000dce2((uint *)&DAT_10021168,local_8c);
      if ((char)*param_1 == '\0') {
        param_1 = (uint *)&DAT_10021168;
      }
      FUN_1000b6f0((uint *)&DAT_100210e4,param_1);
    }
    if (param_3 != (undefined4 *)0x0) {
      FUN_1000cd00(param_3,(undefined4 *)&DAT_100ded4c,6);
    }
    if (param_4 != (undefined4 *)0x0) {
      FUN_1000cd00(param_4,(undefined4 *)&DAT_100ded54,4);
    }
    FUN_1000b6f0(param_2,(uint *)&DAT_10021168);
    puVar2 = (uint *)&DAT_10021168;
  }
  return puVar2;
}


/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100103a9 FUN_100103a9
 * Signature and identifiers may be inferred. Body: 100103a9-1001040a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_100103a9(int param_1,int param_2)

{
  int iVar1;
  size_t sVar2;
  size_t sVar3;
  char local_7c [120];
  
  iVar1 = (*DAT_100dede4)((ushort)param_1 & 0x3ff | 0x400,1,local_7c,0x78);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_10010527(local_7c);
  if ((param_1 != iVar1) && (param_2 != 0)) {
    sVar2 = FUN_10010560(DAT_100dedd4);
    sVar3 = _strlen(DAT_100dedd4);
    if (sVar2 == sVar3) {
      return 0;
    }
  }
  return 1;
}


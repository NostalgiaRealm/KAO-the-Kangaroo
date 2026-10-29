/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10010419 FUN_10010419
 * Signature and identifiers may be inferred. Body: 10010419-1001047a
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10010419(int param_1,int param_2)

{
  int iVar1;
  size_t sVar2;
  size_t sVar3;
  char local_7c [120];
  
  iVar1 = (*DAT_100deddc)((ushort)param_1 & 0x3ff | 0x400,1,local_7c,0x78);
  if (iVar1 == 0) {
    return 0;
  }
  iVar1 = FUN_10010597(local_7c);
  if ((param_1 != iVar1) && (param_2 != 0)) {
    sVar2 = FUN_100105d0(DAT_100dedcc);
    sVar3 = _strlen(DAT_100dedcc);
    if (sVar2 == sVar3) {
      return 0;
    }
  }
  return 1;
}


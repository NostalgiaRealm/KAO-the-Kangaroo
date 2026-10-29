/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000bcdc FUN_1000bcdc
 * Signature and identifiers may be inferred. Body: 1000bcdc-1000bd40
 * Decompiler message: 
 */

int __cdecl FUN_1000bcdc(uint param_1,char *param_2,uint param_3)

{
  int iVar1;
  DWORD *pDVar2;
  
  if ((param_1 < DAT_100e063c) &&
     ((*(byte *)((&DAT_100e0500)[(int)param_1 >> 5] + 4 + (param_1 & 0x1f) * 0x24) & 1) != 0)) {
    FUN_1000ec51(param_1);
    iVar1 = FUN_1000bd41(param_1,param_2,param_3);
    FUN_1000ecb0(param_1);
    return iVar1;
  }
  pDVar2 = FUN_1000e938();
  *pDVar2 = 9;
  pDVar2 = FUN_1000e941();
  *pDVar2 = 0;
  return -1;
}


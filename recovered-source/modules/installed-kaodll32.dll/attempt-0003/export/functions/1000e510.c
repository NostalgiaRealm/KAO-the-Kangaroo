/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000e510 FUN_1000e510
 * Signature and identifiers may be inferred. Body: 1000e510-1000e5bf
 * Decompiler message: 
 */

void __cdecl FUN_1000e510(double *param_1,char *param_2,size_t param_3,int param_4)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  STRFLT unaff_EBP;
  bool bVar5;
  
  DAT_10019890 = (int *)__fltout();
  DAT_10017324 = DAT_10019890[1] + -1;
  iVar1 = *DAT_10019890;
  __fptostr(param_2 + (iVar1 == 0x2d),param_3,(int)DAT_10019890,unaff_EBP);
  DAT_10017328 = DAT_10017324 < DAT_10019890[1] + -1;
  iVar3 = DAT_10019890[1] + -1;
  if ((-5 < iVar3) && (iVar3 < (int)param_3)) {
    bVar5 = DAT_10017324 < DAT_10019890[1] + -1;
    pcVar2 = param_2 + (iVar1 == 0x2d);
    DAT_10017324 = iVar3;
    if (bVar5) {
      do {
        pcVar4 = pcVar2;
        pcVar2 = pcVar4 + 1;
      } while (*pcVar4 != '\0');
      pcVar4[-1] = '\0';
    }
    __cftof_g(param_1,param_2,param_3);
    return;
  }
  DAT_10017324 = iVar3;
  __cftoe_g(param_1,param_2,param_3,param_4);
  return;
}


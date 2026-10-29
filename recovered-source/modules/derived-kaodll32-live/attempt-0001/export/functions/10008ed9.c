/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10008ed9 FUN_10008ed9
 * Signature and identifiers may be inferred. Body: 10008ed9-10008f53
 * Decompiler message: 
 */

undefined4 __cdecl FUN_10008ed9(char *param_1)

{
  char *pcVar1;
  int iVar2;
  undefined4 uVar3;
  
  pcVar1 = FUN_1000ac90((uint *)PTR_s__LASERLOK__Copyright__c__1992_19_100158e4);
  iVar2 = _strncmp(param_1,PTR_s__LASERLOK__Copyright__c__1992_19_100158e4,(size_t)pcVar1);
  if (iVar2 == 0) {
    pcVar1 = FUN_1000ac90((uint *)PTR_s__LASERLOK__Copyright__c__1992_19_100158e4);
    if (*(int *)(param_1 + (int)pcVar1) == 0xa3b43) {
      uVar3 = 1;
    }
    else {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b5353 FUN_004b5353
 * Signature and identifiers may be inferred. Body: 004b5353-004b53bb
 * Decompiler message: 
 */

void FUN_004b5353(int param_1)

{
  int iVar1;
  int iVar2;
  undefined4 local_8;
  
  iVar1 = param_1;
  if (param_1 != 0) {
    if (DAT_00648128 == 3) {
      iVar2 = FUN_004ba49f(param_1);
      if (iVar2 != 0) {
        FUN_004ba4ca(iVar2);
        return;
      }
    }
    else if ((DAT_00648128 == 2) && (iVar2 = FUN_004bb61c(param_1,&local_8,&param_1), iVar2 != 0)) {
      FUN_004bb673(local_8,param_1,iVar2);
      return;
    }
    CallDLL(DAT_00648118,0,iVar1);
  }
  return;
}


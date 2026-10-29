/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b4977 FUN_004b4977
 * Signature and identifiers may be inferred. Body: 004b4977-004b49ea
 * Decompiler message: 
 */

void FUN_004b4977(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  if (DAT_00648128 == 3) {
    if ((param_1 <= DAT_00648114) && (iVar1 = FUN_004ba7f3(param_1), iVar1 != 0)) {
      return;
    }
  }
  else if (DAT_00648128 == 2) {
    if (param_1 == 0) {
      uVar2 = 0x10;
    }
    else {
      uVar2 = param_1 + 0xf & 0xfffffff0;
    }
    if ((uVar2 <= DAT_004e2eac) && (iVar1 = FUN_004bb6b8(uVar2 >> 4), iVar1 != 0)) {
      return;
    }
    goto LAB_004b49da;
  }
  if (param_1 == 0) {
    param_1 = 1;
  }
  uVar2 = param_1 + 0xf & 0xfffffff0;
LAB_004b49da:
  CallDLL(DAT_00648118,0,uVar2);
  return;
}


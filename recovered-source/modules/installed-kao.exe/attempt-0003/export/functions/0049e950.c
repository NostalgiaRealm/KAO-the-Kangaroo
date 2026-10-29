/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049e950 FUN_0049e950
 * Signature and identifiers may be inferred. Body: 0049e950-0049e9ab
 * Decompiler message: 
 */

void FUN_0049e950(int param_1,int param_2)

{
  if (param_2 != 0) {
    thunk_FUN_00438590(param_1);
  }
  if (DAT_005e3564 == 0) {
    if ((&DAT_005e7d70)[param_1 * 0x15] != -1) {
      thunk_FUN_0049dcd0((&DAT_005e7d70)[param_1 * 0x15]);
    }
    if ((undefined4 *)(&DAT_005e7d78)[param_1 * 0x15] != (undefined4 *)0x0) {
      *(undefined4 *)(&DAT_005e7d78)[param_1 * 0x15] = 0;
    }
    (&DAT_005e7d38)[param_1 * 0x15] = 0;
  }
  return;
}


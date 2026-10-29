/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040303f thunk_FUN_0043fb60
 * Signature and identifiers may be inferred. Body: 0040303f-00403043
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043fb60(int param_1,uint param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 * 0x200 + DAT_00635754;
  if (*(int *)(iVar2 + 0xf8) != 0) {
    iVar1 = thunk_FUN_00413dd0(*(undefined4 *)(iVar2 + 0x18c),*(undefined4 *)(iVar2 + 0x104));
    if ((int)param_2 < 0) {
      param_2 = param_2 + iVar1;
    }
    if ((int)param_3 < 0) {
      param_3 = param_3 + iVar1;
    }
    if ((param_2 <= *(uint *)(iVar2 + 0x100)) && (*(uint *)(iVar2 + 0x100) <= param_3)) {
      return 1;
    }
  }
  return 0;
}


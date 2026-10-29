/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00406110 thunk_FUN_00443590
 * Signature and identifiers may be inferred. Body: 00406110-00406114
 * Decompiler message: 
 */

void thunk_FUN_00443590(void)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  
  iVar3 = 0;
  if (0 < DAT_0054c060) {
    puVar2 = &DAT_005435b0;
    do {
      iVar1 = __strcmpi((char *)*puVar2,s_angle_004d2a28);
      if (iVar1 == 0) {
        iVar3 = puVar2[1];
        puVar2[1] = (uint)(iVar3 == 0);
        thunk_FUN_0042ebd0(s_b_angle_found__new_value____i_004d29e8,(uint)(iVar3 == 0));
        return;
      }
      iVar3 = iVar3 + 1;
      puVar2 = puVar2 + 2;
    } while (iVar3 < DAT_0054c060);
  }
  thunk_FUN_0044cd20(DAT_00545db4);
  thunk_FUN_0042ebd0(s_b_angle_not_found_004d2a10);
  return;
}


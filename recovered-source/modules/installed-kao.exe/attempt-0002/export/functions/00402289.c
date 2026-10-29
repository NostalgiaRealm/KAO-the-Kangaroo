/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402289 thunk_FUN_00420500
 * Signature and identifiers may be inferred. Body: 00402289-0040228d
 * Decompiler message: 
 */

void thunk_FUN_00420500(int param_1,float param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((*(char *)(param_1 + 0x60) == 'E') &&
     (iVar1 = thunk_FUN_00407b50(param_1,0x42a00000), iVar1 != 0)) {
    if (((param_2 <= -260.0) || (-110.0 <= param_2)) &&
       (iVar1 = thunk_FUN_00407b50(param_1,0x41400000), iVar1 == 0)) {
      return;
    }
    thunk_FUN_004083b0(param_1,3,0);
    *(undefined1 *)(param_1 + 0x60) = 0x46;
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x2dc) = 0x3f800000;
    uVar2 = thunk_FUN_0049e5c0(s_engine_punch_004cf258,1,0,0x44000000,0x44800000,0,0);
    thunk_FUN_0049e620(uVar2);
  }
  return;
}


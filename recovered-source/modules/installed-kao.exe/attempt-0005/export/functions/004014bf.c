/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004014bf thunk_FUN_0044ddb0
 * Signature and identifiers may be inferred. Body: 004014bf-004014c3
 * Decompiler message: 
 */

undefined4 thunk_FUN_0044ddb0(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  iVar1 = FUN_004b2cb8(DAT_00635514,0x500,&DAT_0055a7d8,0);
  if (iVar1 < 0) {
    thunk_FUN_0042ec60(s_DInput__Init_failure__RC_0x_8X_004d3724,iVar1);
  }
  puVar2 = &DAT_0055a7dc;
  iVar1 = (**(code **)(*DAT_0055a7d8 + 0xc))(DAT_0055a7d8,&DAT_004c8d88,&DAT_0055a7dc,0);
  if (iVar1 < 0) {
LAB_0044de3f:
    thunk_FUN_0042ec60(s_DInput__Keyboard_device_creation_004d36bc,iVar1);
  }
  else {
    iVar1 = (**(code **)(*DAT_0055a7dc + 0x2c))(DAT_0055a7dc,DWORD_ARRAY_004b2ca0);
    if (iVar1 < 0) goto LAB_0044de3f;
    iVar1 = (**(code **)(*DAT_0055a7dc + 0x34))(DAT_0055a7dc,DAT_00634ce8,6);
    if (iVar1 < 0) goto LAB_0044de3f;
    iVar1 = (**(code **)(*DAT_0055a7dc + 0x1c))(DAT_0055a7dc);
    if (iVar1 < 0) goto LAB_0044de3f;
    OutputDebugStringA(s_Keyboard_init_done_succesfull_004d36fc);
  }
  if (puVar2 == (undefined4 *)0x0) {
    DAT_0055a7e0 = (int *)0x0;
  }
  else {
    iVar1 = (**(code **)(*DAT_0055a7d8 + 0xc))(DAT_0055a7d8,&DAT_004c8d78,&DAT_0055a7e0,0);
    if (-1 < iVar1) {
      iVar1 = (**(code **)(*DAT_0055a7e0 + 0x2c))(DAT_0055a7e0,DWORD_ARRAY_004b1c80);
      if (-1 < iVar1) {
        iVar1 = (**(code **)(*DAT_0055a7e0 + 0x34))(DAT_0055a7e0,DAT_00634ce8,5);
        if (-1 < iVar1) {
          iVar1 = (**(code **)(*DAT_0055a7e0 + 0x1c))(DAT_0055a7e0);
          if (-1 < iVar1) {
            OutputDebugStringA(s_Mouse_init_done_succesfull_004d3698);
            goto LAB_0044dece;
          }
        }
      }
    }
    thunk_FUN_0042ec60(s_DInput__Mouse_device_creation_er_004d365c,iVar1);
  }
LAB_0044dece:
  DAT_0055a4e8 = 0;
  puVar2 = &DAT_0055a6b4;
  for (iVar1 = 0x45; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  DAT_0055a6b0 = 0;
  return 1;
}


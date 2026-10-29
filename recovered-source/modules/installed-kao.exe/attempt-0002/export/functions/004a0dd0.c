/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004a0dd0 FUN_004a0dd0
 * Signature and identifiers may be inferred. Body: 004a0dd0-004a10bc
 * Decompiler message: 
 */

void FUN_004a0dd0(void)

{
  int iVar1;
  LSTATUS LVar2;
  uint uVar3;
  int unaff_EBX;
  uint uStack_5c;
  DWORD DStack_58;
  undefined1 *puStack_54;
  undefined1 local_4c [4];
  CHAR aCStack_48 [8];
  CHAR aCStack_40 [12];
  char local_34 [4];
  char local_30 [4];
  char local_2c [4];
  char local_28 [4];
  char local_24;
  char local_20 [4];
  char local_1c [4];
  char local_18 [4];
  char local_14 [4];
  char local_10 [4];
  char local_c [4];
  char local_8 [4];
  char local_4;
  
  puStack_54 = local_4c;
  local_1c = (char  [4])s_DeviceNum_004df6b0._4_4_;
  local_20 = (char  [4])s_DeviceNum_004df6b0._0_4_;
  local_30._0_2_ = s_Vmode_004df6a8._4_2_;
  local_18._0_2_ = s_DeviceNum_004df6b0._8_2_;
  local_24 = s_Windowed_004d35cc[8];
  local_34 = (char  [4])s_Vmode_004df6a8._0_4_;
  local_c = (char  [4])s_Triple_Buffering_004df670._8_4_;
  local_2c = (char  [4])s_Windowed_004d35cc._0_4_;
  local_28 = (char  [4])s_Windowed_004d35cc._4_4_;
  DStack_58 = 0xf003f;
  local_14 = (char  [4])s_Triple_Buffering_004df670._0_4_;
  local_10 = (char  [4])s_Triple_Buffering_004df670._4_4_;
  uStack_5c = 0;
  local_8 = (char  [4])s_Triple_Buffering_004df670._12_4_;
  local_4 = s_Triple_Buffering_004df670[0x10];
  iVar1 = CallDLL(0x80000002);
  if (iVar1 == 0) {
    thunk_FUN_0042ebd0(s_Key_in_registry_found___004df708);
    puStack_54 = (undefined1 *)0x4;
    DStack_58 = 4;
    LVar2 = RegQueryValueExA((HKEY)s_Software_Tate_Developers_Group_D_004df644,local_34,(LPDWORD)0x0
                             ,(LPDWORD)&puStack_54,(LPBYTE)&uStack_5c,&DStack_58);
    if (LVar2 == 0) {
      thunk_FUN_0042ebd0(s_Key___s_value___d_004df6bc,local_34,uStack_5c);
    }
    else {
      thunk_FUN_0042ebd0(s_Key___s_not_found_004df6d4,local_34);
    }
    DAT_00635528 = uStack_5c;
    uVar3 = (*DAT_005ccd78)();
    if (uVar3 < DAT_00635528) {
      DAT_00635528 = 0;
    }
    DStack_58 = 4;
    puStack_54 = (undefined1 *)0x4;
    LVar2 = RegQueryValueExA((HKEY)s_Software_Tate_Developers_Group_D_004df644,aCStack_48,
                             (LPDWORD)0x0,&DStack_58,(LPBYTE)&uStack_5c,(LPDWORD)&puStack_54);
    if (LVar2 == 0) {
      thunk_FUN_0042ebd0(s_Key___s_value___d_004df6bc,aCStack_48,uStack_5c);
    }
    else {
      thunk_FUN_0042ebd0(s_Key___s_not_found_004df6d4,aCStack_48);
    }
    DAT_00635524 = uStack_5c;
    uVar3 = (*DAT_005ccd70)(DAT_00635528);
    if (uVar3 < DAT_00635524) {
      DAT_00635524 = 0;
    }
    DStack_58 = 4;
    puStack_54 = (undefined1 *)0x4;
    LVar2 = RegQueryValueExA((HKEY)s_Software_Tate_Developers_Group_D_004df644,aCStack_40,
                             (LPDWORD)0x0,&DStack_58,(LPBYTE)&uStack_5c,(LPDWORD)&puStack_54);
    if (LVar2 == 0) {
      thunk_FUN_0042ebd0(s_Key___s_value___d_004df6bc,aCStack_40,uStack_5c);
    }
    else {
      thunk_FUN_0042ebd0(s_Key___s_not_found_004df6d4,aCStack_40);
    }
    DAT_00635520 = uStack_5c;
    (*DAT_005ccd84)(DAT_00635528,&stack0xffffffb0,local_4c);
    if ((unaff_EBX == 0 & DAT_00635520) != 0) {
      DAT_00635520 = 0;
    }
    DStack_58 = 4;
    puStack_54 = (undefined1 *)0x4;
    LVar2 = RegQueryValueExA((HKEY)s_Software_Tate_Developers_Group_D_004df644,local_28,(LPDWORD)0x0
                             ,&DStack_58,(LPBYTE)&uStack_5c,(LPDWORD)&puStack_54);
    if (LVar2 == 0) {
      thunk_FUN_0042ebd0(s_Key___s_value___d_004df6bc,local_28,uStack_5c);
    }
    else {
      thunk_FUN_0042ebd0(s_Key___s_not_found_004df6d4,local_28);
    }
    DAT_004dfb58 = uStack_5c;
    thunk_FUN_0042ebd0(s_Dev___d__Vmode___d__004df6ec,DAT_00635528,DAT_00635524);
    DAT_005ef39c = 1;
    CallDLL(s_Software_Tate_Developers_Group_D_004df644);
    return;
  }
  DAT_005ef39c = 0;
  CallDLL(s_Software_Tate_Developers_Group_D_004df644);
  return;
}


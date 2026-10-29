/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b9a thunk_FUN_004a0ae0
 * Signature and identifiers may be inferred. Body: 00401b9a-00401b9e
 * Decompiler message: 
 */

void thunk_FUN_004a0ae0(void)

{
  undefined1 *puStack_80;
  undefined4 uStack_7c;
  CHAR aCStack_78 [8];
  undefined1 *puStack_70;
  CHAR *pCStack_6c;
  CHAR aCStack_64 [3];
  undefined1 uStack_61;
  undefined1 auStack_60 [8];
  CHAR aCStack_58 [4];
  char acStack_54 [4];
  char acStack_50 [4];
  char acStack_4c [4];
  char acStack_48 [4];
  char cStack_44;
  char acStack_40 [4];
  char acStack_3c [4];
  char acStack_38 [4];
  char acStack_34 [4];
  char acStack_30 [4];
  char acStack_2c [4];
  char acStack_28 [4];
  char acStack_24 [4];
  char acStack_20 [4];
  char acStack_1c [4];
  char cStack_18;
  char acStack_14 [4];
  char acStack_10 [4];
  char acStack_c [4];
  char acStack_8 [4];
  char cStack_4;
  
  acStack_40 = (char  [4])s_DeviceNum_004df6b0._0_4_;
  acStack_3c = (char  [4])s_DeviceNum_004df6b0._4_4_;
  uStack_61 = DAT_00522c90;
  acStack_54 = (char  [4])s_Vmode_004df6a8._0_4_;
  acStack_50._0_2_ = s_Vmode_004df6a8._4_2_;
  acStack_38._0_2_ = s_DeviceNum_004df6b0._8_2_;
  acStack_48 = (char  [4])s_Windowed_004d35cc._4_4_;
  cStack_44 = s_Windowed_004d35cc[8];
  acStack_4c = (char  [4])s_Windowed_004d35cc._0_4_;
  acStack_24 = (char  [4])s_Gamma_Correction_004df694._4_4_;
  acStack_20 = (char  [4])s_Gamma_Correction_004df694._8_4_;
  acStack_28 = (char  [4])s_Gamma_Correction_004df694._0_4_;
  cStack_18 = s_Gamma_Correction_004df694[0x10];
  acStack_34 = (char  [4])s_Gamma_Value_004df684._0_4_;
  acStack_1c = (char  [4])s_Gamma_Correction_004df694._12_4_;
  acStack_2c = (char  [4])s_Gamma_Value_004df684._8_4_;
  acStack_14 = (char  [4])s_Triple_Buffering_004df670._0_4_;
  acStack_30 = (char  [4])s_Gamma_Value_004df684._4_4_;
  acStack_c = (char  [4])s_Triple_Buffering_004df670._8_4_;
  acStack_8 = (char  [4])s_Triple_Buffering_004df670._12_4_;
  pCStack_6c = aCStack_58;
  acStack_10 = (char  [4])s_Triple_Buffering_004df670._4_4_;
  puStack_70 = auStack_60;
  cStack_4 = s_Triple_Buffering_004df670[0x10];
  aCStack_78[4] = '\0';
  aCStack_78[5] = '\0';
  aCStack_78[6] = '\0';
  aCStack_78[7] = '\0';
  aCStack_78[0] = '?';
  aCStack_78[1] = '\0';
  aCStack_78[2] = '\x0f';
  aCStack_78[3] = '\0';
  puStack_80 = &uStack_61;
  uStack_7c = 0;
  CallDLL(0x80000002,s_Software_Tate_Developers_Group_D_004df644);
  puStack_80 = DAT_00635528;
  RegSetValueExA((HKEY)0x0,aCStack_64,0,4,(BYTE *)&puStack_80,4);
  puStack_80 = DAT_00635524;
  RegSetValueExA((HKEY)0x0,aCStack_78,0,4,(BYTE *)&puStack_80,4);
  puStack_80 = DAT_00635520;
  RegSetValueExA((HKEY)0x0,(LPCSTR)&puStack_70,0,4,(BYTE *)&puStack_80,4);
  puStack_80 = (undefined1 *)0x0;
  RegSetValueExA((HKEY)0x0,acStack_4c,0,4,(BYTE *)&puStack_80,4);
  puStack_80 = (undefined1 *)0x0;
  RegSetValueExA((HKEY)0x0,aCStack_58,0,4,(BYTE *)&puStack_80,4);
  puStack_80 = DAT_004dfb58;
  RegSetValueExA((HKEY)0x0,acStack_38,0,4,(BYTE *)&puStack_80,4);
  CallDLL(0);
  return;
}


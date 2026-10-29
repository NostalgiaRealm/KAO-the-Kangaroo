/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10002cfd FUN_10002cfd
 * Signature and identifiers may be inferred. Body: 10002cfd-10002d9d
 * Decompiler message: 
 */

undefined4 FUN_10002cfd(void)

{
  uint *puVar1;
  undefined4 uVar2;
  ushort *_Str2;
  int iVar3;
  uint local_6c [25];
  HFILE local_8;
  
  GetSystemDirectoryA((LPSTR)local_6c,100);
  puVar1 = (uint *)FUN_100026ee((ushort *)s_EnCd_systm_dat_10015c40);
  FUN_1000b088(local_6c,puVar1);
  local_8 = _lopen((LPCSTR)local_6c,2);
  if (local_8 == -1) {
    uVar2 = 0;
  }
  else {
    _lread(local_8,local_6c,0x5a);
    _lclose(local_8);
    _Str2 = FUN_100026ee((ushort *)&DAT_10015c50);
    iVar3 = _strcmp((char *)local_6c,(char *)_Str2);
    if (iVar3 == 0) {
      uVar2 = 1;
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}


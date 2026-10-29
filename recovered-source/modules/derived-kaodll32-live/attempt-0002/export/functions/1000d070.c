/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 1000d070 __setargv
 * Signature and identifiers may be inferred. Body: 1000d070-1000d10a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* Library Function - Single Match
    __setargv
   
   Library: Visual Studio 1998 Release */

int __cdecl __setargv(void)

{
  undefined4 *puVar1;
  byte *pbVar2;
  int local_8;
  int local_4;
  
  GetModuleFileNameA((HMODULE)0x0,s_C__Program_Files__x86__KAO_the_K_10019788,0x104);
  _DAT_10016b98 = s_C__Program_Files__x86__KAO_the_K_10019788;
  pbVar2 = (byte *)s_C__Program_Files__x86__KAO_the_K_10019788;
  if (*DAT_1001d02c != 0) {
    pbVar2 = DAT_1001d02c;
  }
  parse_cmdline(pbVar2,(undefined4 *)0x0,(byte *)0x0,&local_8,&local_4);
  puVar1 = (undefined4 *)FUN_1000ba10(local_8 * 4 + local_4);
  if (puVar1 == (undefined4 *)0x0) {
    __amsg_exit(8);
  }
  parse_cmdline(pbVar2,puVar1,(byte *)(puVar1 + local_8),&local_8,&local_4);
  _DAT_10016b80 = puVar1;
  _DAT_10016b7c = local_8 + -1;
  return local_8 + -1;
}


/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000119a thunk_FUN_10007070
 * Signature and identifiers may be inferred. Body: 1000119a-1000119e
 * Decompiler message: 
 */

uint __cdecl
thunk_FUN_10007070(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                  int param_5)

{
  int iVar1;
  
  if (param_5 == 1) {
    if ((((ushort)param_1 == 0) && ((ushort)param_2 == 0)) && ((ushort)param_3 == 0)) {
      param_4 = 0xff;
    }
    else {
      param_4 = 0;
    }
  }
  iVar1 = param_5 * 0x24;
  return CONCAT22((short)((uint)param_4 >> 0x10),
                  (ushort)param_4 >>
                  (8U - (char)*(undefined4 *)(&DAT_10025dc0 + param_5 * 0x24) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025db0 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_3 >> 0x10),
                  (ushort)param_3 >> (8U - (char)*(undefined4 *)(&DAT_10025dbc + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025dac + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_2 >> 0x10),
                  (ushort)param_2 >> (8U - (char)*(undefined4 *)(&DAT_10025db8 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da8 + iVar1) & 0x1f) |
         CONCAT22((short)((uint)param_1 >> 0x10),
                  (ushort)param_1 >> (8U - (char)*(undefined4 *)(&DAT_10025db4 + iVar1) & 0x1f)) <<
         ((byte)*(undefined4 *)(&DAT_10025da4 + iVar1) & 0x1f);
}


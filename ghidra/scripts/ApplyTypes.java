// Parses ghidra/types/samp_types.h, copies the *Layout structures into the class structures
// (the type of `this`), and sets the signatures of RPC handlers and CNetGame methods.
import ghidra.app.script.GhidraScript;
import ghidra.app.util.cparser.C.*;
import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.program.model.data.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.app.util.NamespaceUtils;
import java.util.*;

public class ApplyTypes extends GhidraScript {
    DataTypeManager dtm;

    DataType T(String n) {
        List<DataType> l = new ArrayList<>(); dtm.findDataTypes(n, l);
        for (DataType d : l) if (d.getCategoryPath().getName().contains("samp_types")) return d;
        return l.isEmpty() ? null : l.get(0);
    }

    GhidraClass toClass(String name) throws Exception {
        SymbolTable st = currentProgram.getSymbolTable();
        Namespace g = currentProgram.getGlobalNamespace();
        Namespace ns = st.getNamespace(name, g);
        if (ns == null) ns = st.createNameSpace(g, name, SourceType.USER_DEFINED);
        if (!(ns instanceof GhidraClass)) ns = NamespaceUtils.convertNamespaceToClass(ns);
        return (GhidraClass) ns;
    }

    // Copies the fields of layout into the class structure that Ghidra uses as the type of this.
    void bindLayout(String cls, String layoutName) throws Exception {
        GhidraClass c = toClass(cls);
        Structure target = VariableUtilities.findOrCreateClassStruct(c, dtm);
        Structure layout = (Structure) T(layoutName);
        if (layout == null) { println("no layout " + layoutName); return; }
        target.setPackingEnabled(false);
        target.deleteAll();
        int cur = target.isZeroLength() ? 0 : target.getLength();
        if (layout.getLength() > cur) target.growStructure(layout.getLength() - cur);
        for (DataTypeComponent dc : layout.getDefinedComponents())
            target.replaceAtOffset(dc.getOffset(), dc.getDataType(), dc.getLength(), dc.getFieldName(), dc.getComment());
        println("bound " + target.getPathName() + " len=0x" + Integer.toHexString(target.getLength()));
    }

    void sig(Function f, String proto, String cc) throws Exception {
        FunctionDefinitionDataType fd = CParserUtils.parseSignature((ghidra.app.services.DataTypeManagerService) null, currentProgram, proto);
        if (fd == null) { println("bad sig " + proto); return; }
        new ApplyFunctionSignatureCmd(f.getEntryPoint(), fd, SourceType.USER_DEFINED).applyTo(currentProgram);
        f.setCallingConvention(cc);
    }

    @Override public void run() throws Exception {
        dtm = currentProgram.getDataTypeManager();
        CParser p = new CParser(dtm, true, null);
        p.parse(new java.io.FileInputStream("D:/samp.dll/ghidra/types/samp_types.h"));

        bindLayout("CNetGame", "CNetGameLayout");
        bindLayout("CPlayerPool", "CPlayerPoolLayout");
        bindLayout("CLocalPlayer", "CLocalPlayerLayout");
        bindLayout("CRemotePlayer", "CRemotePlayerLayout");
        bindLayout("BitStream", "BitStreamLayout");
        bindLayout("CVehiclePool", "CVehiclePoolLayout");

        int n = 0;
        FunctionIterator it = currentProgram.getListing().getFunctions(true);
        while (it.hasNext()) {
            Function f = it.next(); String full = f.getName(true), nm = f.getName();
            try {
                if (full.startsWith("RPC::")) { sig(f, "void " + nm + "(RPCParameters *rpcParams)", "__cdecl"); n++; }
                else if (full.startsWith("CNetGame::Packet_")) { sig(f, "void " + nm + "(Packet *pkt)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SendTrailerData")) { sig(f, "void SendTrailerData(uint16_t trailerId)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SendUnoccupiedData")) { sig(f, "void SendUnoccupiedData(uint16_t vehicleId, uint8_t seatId)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SendBulletData")) { sig(f, "void SendBulletData(BULLET_HIT_INFO *hit)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::ShouldSendSync")) { sig(f, "int ShouldSendSync(void *last, void *cur, int size)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::GetSpecialAction")) { sig(f, "uint8_t GetSpecialAction(void)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::CLocalPlayer")) { sig(f, "CLocalPlayer * CLocalPlayer(void)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::Spawn")) { sig(f, "int Spawn(void)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SetSpawnInfo")) { sig(f, "void SetSpawnInfo(PLAYER_SPAWN_INFO *info)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SetUnk2DA")) { sig(f, "void SetUnk2DA(int a, int b)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::SetSpectating")) { sig(f, "void SetSpectating(int spectating)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::HandleClassSelectionOutcome")) { sig(f, "void HandleClassSelectionOutcome(int accepted)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::RequestClass")) { sig(f, "void RequestClass(int classId)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::ReturnToClassSelection") || full.equals("CLocalPlayer::RequestSpawn") || full.equals("CLocalPlayer::SendRequestSpawn")
                      || full.equals("CLocalPlayer::NextClass") || full.equals("CLocalPlayer::PrevClass") || full.equals("CLocalPlayer::ProcessClassSelection")) { sig(f, "void " + nm + "(void)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::Process")) { sig(f, "int Process(void)", "__thiscall"); n++; }
                else if (full.equals("CLocalPlayer::HaveKeysChanged")) { sig(f, "int HaveKeysChanged(uint16_t keys, uint16_t ud, uint16_t lr)", "__thiscall"); n++; }
                else if (full.startsWith("CLocalPlayer::Get") && full.endsWith("SendRate")) { sig(f, "uint32_t " + nm + "(void)", "__thiscall"); n++; }
                else if (full.startsWith("CLocalPlayer::Send")) { sig(f, "void " + nm + "(void)", "__thiscall"); n++; }
                else if (full.equals("CNetGame::CNetGame")) { sig(f, "CNetGame * CNetGame(char *host, int port, char *nick, char *pass)", "__thiscall"); n++; }
                else if (full.equals("CNetGame::SetMapIcon")) { sig(f, "void SetMapIcon(uint8_t id, float x, float y, float z, uint8_t type, int color, int style)", "__thiscall"); n++; }
                else if (full.equals("CNetGame::DisableMapIcon")) { sig(f, "void DisableMapIcon(uint8_t id)", "__thiscall"); n++; }
                else if (full.startsWith("CNetGame::") && !nm.startsWith("~") && Arrays.stream(f.getParameters()).noneMatch(x -> !x.isAutoParameter())) { sig(f, "void " + nm + "(void)", "__thiscall"); n++; }
                else if (full.equals("CNetGame::~CNetGame")) { f.setCallingConvention("__thiscall"); n++; }
            } catch (Exception e) { println("fail " + full + ": " + e); }
        }
        println("ApplyTypes: " + n + " signatures");
    }
}

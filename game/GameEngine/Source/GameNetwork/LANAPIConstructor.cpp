// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/stringinline
// BFME LANAPI constructor at 006854F0; caller ILT 0003ECC5 and vtable 0111AF50.
// Compiler-only barriers preserve the two retail store scheduling windows.
#include <stdlib.h>
#include "StringInline.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

#include "../../Include/Common/ScalarTypes.h"





class SubsystemInterface
{
public:
	SubsystemInterface(void);
	virtual ~SubsystemInterface(void);
	virtual void init(void) = 0;
	virtual Bool loadIniFilesFromLegend(void);
	virtual void postProcessLoad(void);
	virtual void reset(void) = 0;
	virtual void update(void) = 0;
	virtual Bool rva00067940(Int arg);
	virtual void unidentifiedSlot07(void);
	virtual void unidentifiedSlot08(Int arg);
};

class LANAPIInterface
{
public:
	enum ChatType { LANCHAT_NORMAL };
	enum ReturnType { RET_OK };
};

class LANGameInfo;
struct LANPlayer;
struct LANMessage;
struct TransportAddress;

struct IPAddr
{
	IPAddr() : m_ip(0), m_port(0) { }

	UnsignedInt m_ip;
	UnsignedShort m_port;
};

class Transport
{
public:
	Transport(void);
private:
	// Only the retail allocation size is needed here; Transport owns the layout.
	UnsignedByte m_unmodelled000[0x410e4];
};

// The slots follow retail's table; see identity_evidence/0111af50-lanapi-table.md.
class LANAPI : public SubsystemInterface
{
public:
	typedef LANAPIInterface::ChatType ChatType;
	typedef LANAPIInterface::ReturnType ReturnType;

	virtual ~LANAPI(void);
	virtual void init( void );
	virtual void reset( void );
	virtual void update( void );
	virtual void setIsActive( Bool isActive );
	virtual void RequestLocations( void );
	virtual void RequestGameJoin( LANGameInfo *game, const IPAddr &address = IPAddr() );
	virtual void RequestGameJoinDirectConnect( const IPAddr &address );
	virtual void RequestGameLeave( void );
	virtual void RequestAccept( void );
	virtual void RequestHasMap( void );
	virtual void RequestChat( UnicodeString message, ChatType format );
	virtual void RequestEnableMPSetupUI( Bool enable );
	virtual void RequestGameStart( void );
	virtual void RequestGameStartTimer( Int seconds );
	virtual void RequestGameOptions( AsciiString gameOptions, Bool isPublic, const IPAddr &address = IPAddr() );
	virtual void _bfme_requestSerializedGameInfo( Bool isPublic, TransportAddress *address );
	virtual void RequestGameCreate( UnicodeString gameName, Bool isDirectConnect );
	virtual void RequestGameAnnounce( void );
	virtual void RequestSetName( UnicodeString newName );
	virtual void RequestLobbyLeave( Bool forced );
	virtual void ResetGameStartTimer( void );
	virtual void OnGameList( LANGameInfo *gameList );
	virtual void OnPlayerList( LANPlayer *playerList );
	virtual void OnGameJoin( ReturnType ret, LANGameInfo *theGame, const LANMessage *msg );
	virtual void OnPlayerJoin( Int slot, UnicodeString playerName );
	virtual void OnHostLeave( void );
	virtual void OnPlayerLeave( UnicodeString player );
	virtual void OnAccept( const IPAddr &player, Bool status );
	virtual void OnHasMap( const IPAddr &player, Bool status );
	virtual void OnChat( UnicodeString player, const IPAddr &address, UnicodeString message, ChatType format );
	virtual void OnGameStart( void );
	virtual void OnGameStartTimer( Int seconds );
	virtual void OnGameOptions( const IPAddr &player, Int playerSlot, AsciiString options );
	virtual Bool _bfme_onSerializedGameInfo_00689170( TransportAddress *address, Int slot, char *data, UnsignedInt size );
	virtual void OnGameCreate( ReturnType ret );
	virtual void OnNameChange( const IPAddr &address, UnicodeString newName );
	virtual LANGameInfo *LookupGame( UnicodeString gameName );
	virtual LANGameInfo *LookupGameByListOffset( Int offset );
	virtual Bool SetLocalIP( UnsignedInt localIP );
	virtual void SetLocalIP( AsciiString localIP );
	virtual Bool AmIHost( void );
	virtual UnicodeString GetMyName( void );
	virtual LANGameInfo *rva00685620( void );
	virtual void fillInLANMessage( LANMessage *msg );
	virtual void checkMOTD( void );
	virtual Bool isLoopbackAddress( void );
	virtual void OnEnableMPSetupUI( Bool enable );
	virtual void OnInActive( const IPAddr &address );
	virtual LANPlayer *LookupPlayer( const IPAddr &address );
	virtual IPAddr *rva00685630( void );

	LANAPI(void);

protected:
	UnsignedByte m_bfme_0x04[4];
	void *m_lobbyPlayers;
	void *m_games;
	UnicodeString m_name;
	AsciiString m_userName;
	AsciiString m_hostName;
	UnsignedInt m_gameStartTime;
	Int m_gameStartSeconds;
	Int m_pendingAction;
	UnsignedInt m_expiration;
	UnsignedInt m_actionTimeout;
	UnsignedInt m_directConnectRemoteIP;
	UnsignedShort m_directConnectRemotePort;
	UnsignedInt m_lastResendTime;
	Bool m_isInLANMenu;
	Bool m_inLobby;
	UnsignedByte m_bfme_0x3e[2];
	void *m_currentGame;
	UnsignedInt m_localIP;
	UnsignedShort m_localPort;
	UnsignedShort m_bfme_0x4a;
	Transport *m_transport;
	UnsignedInt m_broadcastAddr;
	UnsignedInt m_lastUpdate;
	Bool m_isActive;
	Bool m_bfme_0x59;
	UnsignedShort m_bfme_0x5a;
	UnsignedInt m_bfme_0x5c;
	UnsignedInt m_bfme_0x60;
	UnsignedInt m_bfme_0x64;
};

LANAPI::LANAPI(void)
	: m_lobbyPlayers(0), m_games(0)
{
	m_gameStartTime = 0;
	m_gameStartSeconds = 0;
	m_pendingAction = 0;
	m_expiration = 0;
	m_actionTimeout = getenv("_EA_RTS_HEADLESS") ? 50000 : 5000;
	m_directConnectRemoteIP = 0;
	m_directConnectRemotePort = 0;
	_ReadWriteBarrier();
	m_lastResendTime = 0;
	m_isInLANMenu = true;
	m_inLobby = true;
	m_currentGame = 0;
	m_localIP = 0;
	m_localPort = 0;
	_ReadWriteBarrier();
	m_transport = 0;
	m_broadcastAddr = 0xffffffff;
	m_lastUpdate = 0;
	m_isActive = true;
	m_bfme_0x59 = false;
	m_bfme_0x5c = 0;
	m_bfme_0x60 = 0;
	m_bfme_0x64 = 0;
	m_transport = new Transport;
}

/*
**	Command & Conquer Generals Zero Hour(tm)
**	Copyright 2025 Electronic Arts Inc.
**
**	This program is free software: you can redistribute it and/or modify
**	it under the terms of the GNU General Public License as published by
**	the Free Software Foundation, either version 3 of the License, or
**	(at your option) any later version.
**
**	This program is distributed in the hope that it will be useful,
**	but WITHOUT ANY WARRANTY; without even the implied warranty of
**	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
**	GNU General Public License for more details.
**
**	You should have received a copy of the GNU General Public License
**	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

////////////////////////////////////////////////////////////////////////////////
//																																						//
//  (c) 2001-2003 Electronic Arts Inc.																				//
//																																						//
////////////////////////////////////////////////////////////////////////////////

// LANAPI.h ///////////////////////////////////////////////////////////////
// LANAPI singleton class - defines interface to LAN broadcast communications
// Author: Matthew D. Campbell, October 2001

#pragma once

#ifndef _LANAPI_H_
#define _LANAPI_H_

#include "GameNetwork/Transport.h"
#include "GameNetwork/NetworkInterface.h"
#include "GameNetwork/NetworkDefs.h"
#include "GameNetwork/LANPlayer.h"
#include "GameNetwork/LANGameInfo.h"

//static const Int g_lanPlayerNameLength = 20;
static const Int g_lanPlayerNameLength = 12; // reduced length because of game option length
//static const Int g_lanLoginNameLength = 16;
//static const Int g_lanHostNameLength = 16;
static const Int g_lanLoginNameLength = 1;
static const Int g_lanHostNameLength = 1;
//static const Int g_lanGameNameLength = 32;
static const Int g_lanGameNameLength = 16; // reduced length because of game option length
static const Int g_lanGameNameReservedLength = 16; // save N wchars for ID info
static const Int g_lanMaxChatLength = 100;
static const Int m_lanMaxOptionsLength = MAX_PACKET_SIZE - ( 8 + (g_lanGameNameLength+1)*2 + 4 + (g_lanPlayerNameLength+1)*2
																														+ (g_lanLoginNameLength+1) + (g_lanHostNameLength+1) );
static const Int g_maxSerialLength = 23; // including the trailing '\0'

struct LANMessage;

/**
 * The LANAPI class is used to instantiate a singleton which 
 * implements the interface to all LAN broadcast communications.
 */
// The ip and port that identify a LAN participant.
struct IPAddr
{
	IPAddr() : m_ip(0), m_port(0) { }

	UnsignedInt m_ip;
	UnsignedShort m_port;
};
struct TransportAddress;

class LANAPIInterface : public SubsystemInterface
{
public:

	LANAPIInterface();
	virtual ~LANAPIInterface() { }	// inline: ~LANAPI restores the interface table itself

	enum ChatType
	{
		LANCHAT_NORMAL = 0,
		LANCHAT_EMOTE,
		LANCHAT_SYSTEM,
		LANCHAT_MAX
	};

	enum ReturnType
	{
		RET_OK,							// Any function
		RET_TIMEOUT,				// OnGameJoin/Leave/Start, etc
		RET_GAME_FULL,			// OnGameJoin
		RET_DUPLICATE_NAME,	// OnGameJoin
		RET_CRC_MISMATCH,		// OnGameJoin
		RET_SERIAL_DUPE,		// OnGameJoin
		RET_GAME_STARTED,		// OnGameJoin
		RET_GAME_EXISTS,		// OnGameCreate
		RET_GAME_GONE,			// OnGameJoin
		RET_BUSY,						// OnGameCreate/Join/etc if another action is in progress
		RET_UNKNOWN,				// Default message for oddity
		RET_MAX
	};
	UnicodeString getErrorStringFromReturnType( ReturnType ret );

	// The virtuals follow retail's table (VA 0x0111AE50), 52 slots; see
	// identity_evidence/0111af50-lanapi-table.md.
	virtual void init( void ) = 0;
	virtual void reset( void ) = 0;
	virtual void update( void ) = 0;
	virtual void setIsActive( Bool isActive ) = 0;
	virtual void RequestLocations( void ) = 0;
	virtual void RequestGameJoin( LANGameInfo *game, const IPAddr &address = IPAddr() ) = 0;
	virtual void RequestGameJoinDirectConnect( const IPAddr &address ) = 0;
	virtual void RequestGameLeave( void ) = 0;
	virtual void RequestAccept( void ) = 0;
	virtual void RequestHasMap( void ) = 0;
	virtual void RequestChat( UnicodeString message, ChatType format ) = 0;
	virtual void RequestEnableMPSetupUI( Bool enable ) = 0;
	virtual void RequestGameStart( void ) = 0;
	virtual void RequestGameStartTimer( Int seconds ) = 0;
	virtual void RequestGameOptions( AsciiString gameOptions, Bool isPublic, const IPAddr &address = IPAddr() ) = 0;
	virtual void _bfme_requestSerializedGameInfo( Bool isPublic, TransportAddress *address ) = 0;
	virtual void RequestGameCreate( UnicodeString gameName, Bool isDirectConnect ) = 0;
	virtual void RequestGameAnnounce( void ) = 0;
	virtual void RequestSetName( UnicodeString newName ) = 0;
	virtual void RequestLobbyLeave( Bool forced ) = 0;
	virtual void ResetGameStartTimer( void ) = 0;
	virtual void OnGameList( LANGameInfo *gameList ) = 0;
	virtual void OnPlayerList( LANPlayer *playerList ) = 0;
	virtual void OnGameJoin( ReturnType ret, LANGameInfo *theGame, const LANMessage *msg ) = 0;
	virtual void OnPlayerJoin( Int slot, UnicodeString playerName ) = 0;
	virtual void OnHostLeave( void ) = 0;
	virtual void OnPlayerLeave( UnicodeString player ) = 0;
	virtual void OnAccept( const IPAddr &player, Bool status ) = 0;
	virtual void OnHasMap( const IPAddr &player, Bool status ) = 0;
	virtual void OnChat( UnicodeString player, const IPAddr &address, UnicodeString message, ChatType format ) = 0;
	virtual void OnGameStart( void ) = 0;
	virtual void OnGameStartTimer( Int seconds ) = 0;
	virtual void OnGameOptions( const IPAddr &player, Int playerSlot, AsciiString options ) = 0;
	virtual Bool _bfme_onSerializedGameInfo_00689170( TransportAddress *address, Int slot, char *data, UnsignedInt size ) = 0;
	virtual void OnGameCreate( ReturnType ret ) = 0;
	virtual void OnNameChange( const IPAddr &address, UnicodeString newName ) = 0;
	virtual LANGameInfo *LookupGame( UnicodeString gameName ) = 0;
	virtual LANGameInfo *LookupGameByListOffset( Int offset ) = 0;
	virtual Bool SetLocalIP( UnsignedInt localIP ) = 0;
	virtual void SetLocalIP( AsciiString localIP ) = 0;
	virtual Bool AmIHost( void ) = 0;
	virtual UnicodeString GetMyName( void ) = 0;
	virtual LANGameInfo *rva00685620( void ) = 0;
	virtual void fillInLANMessage( LANMessage *msg ) = 0;
	virtual void checkMOTD( void ) = 0;
	virtual Bool isLoopbackAddress( void ) = 0;
};


/**
 * The LANAPI class is used to instantiate a singleton which 
 * implements the interface to all LAN broadcast communications.
 */
class LANAPI : public LANAPIInterface
{
public:

	LANAPI();
	virtual ~LANAPI();

	// Retail's table (VA 0x0111AF50), 56 slots: the interface's 52 and four more.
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

protected:

	enum PendingActionType
	{
		ACT_NONE = 0,
		ACT_JOIN,
		ACT_JOINDIRECTCONNECT,
		ACT_LEAVE,
		ACT_MAX
	};

	static const UnsignedInt s_resendDelta; // in ms

protected:
	LANPlayer *					m_lobbyPlayers;			///< List of players in the lobby
	LANGameInfo *				m_games;								///< List of games
	UnicodeString				m_name;							///< Who do we think we are?
	AsciiString					m_userName;						///< login name
	AsciiString					m_hostName;						///< machine name
	UnsignedInt					m_gameStartTime;
	Int									m_gameStartSeconds;

	PendingActionType		m_pendingAction;	///< What action are we performing?
	UnsignedInt					m_expiration;						///< When should we give up on our action?
	UnsignedInt					m_actionTimeout;
	UnsignedInt					m_directConnectRemoteIP;///< The IP address of the game we are direct connecting to.

	// Four bytes BFME added sit here, and FOUR independent retail bodies agree on
	// what follows them: LANAPI::update tests m_isInLANMenu as a byte at this+0x3C
	// (`cmp byte ptr [esi+0x3c],1`), RequestSetName reaches m_lastResendTime at
	// +0x38 and m_inLobby at +0x3D, RequestAccept reads m_inLobby at +0x3D and
	// m_currentGame at +0x40, and RequestGameOptions reads m_currentGame at +0x40.
	// Zero Hour's order lands the four at +0x34, +0x38, +0x39 and +0x3C.
	// What occupies the four bytes is unknown.
	char								_bfme_hole_beforeResendTimer[4];

	// Resend timer ---------------------------------------------------------------------------
	UnsignedInt					m_lastResendTime;						///< +0x38, in ms

	Bool								m_isInLANMenu;					///< +0x3C, true while we are in a LAN menu
	Bool								m_inLobby;											///< +0x3D, are we in the lobby (not in a game)?
	LANGameInfo *				m_currentGame;							///< +0x40, game (setup screen) we are in (NULL for lobby)
	//LANGameInfo *m_currentGameInfo;			///< Pointer to game setup info we are currently in.

	UnsignedInt					m_localIP;									///< +0x44
	// RequestLobbyLeave and update both reach m_transport at this+0x4C; these are
	// what is left of the eight bytes this header used to need before the block
	// above was corrected.
	char								_bfme_hole_beforeTransport[4];
	Transport*					m_transport;								///< +0x4C

	UnsignedInt					m_broadcastAddr;

	UnsignedInt					m_lastUpdate;
	// Zero Hour's demo hack, and BFME took its own advice and removed it: retail's
	// ~LANAPI destroys exactly three strings (+0x10, +0x14, +0x18) and nothing at
	// +0x58, and retail's RequestGameOptions never writes it.  The slot is still
	// four bytes of something, so it stays as storage rather than disappearing.
	UnsignedInt					_bfme_unused_0x58;					///< was AsciiString m_lastGameopt

	Bool								m_isActive;			///< is the game currently active?

protected:
	void sendMessage(LANMessage *msg, UnsignedInt ip = 0); // Convenience function
	void removePlayer(LANPlayer *player);
	void removeGame(LANGameInfo *game);
	void addPlayer(LANPlayer *player);
	void addGame(LANGameInfo *game);
	AsciiString createSlotString( void );

	// Functions to handle incoming messages -----------------------------------
	void handleRequestLocations( LANMessage *msg, UnsignedInt senderIP );
	void handleGameAnnounce( LANMessage *msg, UnsignedInt senderIP );
	void handleLobbyAnnounce( LANMessage *msg, UnsignedInt senderIP );
	void handleRequestGameInfo( LANMessage *msg, UnsignedInt senderIP );
	void handleRequestJoin( LANMessage *msg, UnsignedInt senderIP );
	void handleJoinAccept( LANMessage *msg, UnsignedInt senderIP );
	void handleJoinDeny( LANMessage *msg, UnsignedInt senderIP );
	void handleRequestGameLeave( LANMessage *msg, UnsignedInt senderIP );
	void handleRequestLobbyLeave( LANMessage *msg, UnsignedInt senderIP );
	void handleSetAccept( LANMessage *msg, UnsignedInt senderIP );
	void handleHasMap( LANMessage *msg, UnsignedInt senderIP );
	void handleChat( LANMessage *msg, UnsignedInt senderIP );
	void handleGameStart( LANMessage *msg, UnsignedInt senderIP );
	void handleGameStartTimer( LANMessage *msg, UnsignedInt senderIP );
	void handleGameOptions( LANMessage *msg, UnsignedInt senderIP );
	void handleInActive( LANMessage *msg, UnsignedInt senderIP );

};



/**
 * LAN message class
 */
#pragma pack(push, 1)
struct LANMessage
{
	enum											///< What kind of message are we?
	{
		// Locating everybody
		MSG_REQUEST_LOCATIONS,	///< Hey, where is everybody?
		MSG_GAME_ANNOUNCE,			///< Here I am, and here's my game info!
		MSG_LOBBY_ANNOUNCE,			///< Hey, I'm in the lobby!

		// Joining games
		MSG_REQUEST_JOIN,				///< Let me in!  Let me in!
		MSG_JOIN_ACCEPT,				///< Okay, you can join.
		MSG_JOIN_DENY,					///< Go away!  We don't want any!

		// Leaving games
		MSG_REQUEST_GAME_LEAVE,	///< I want to leave the game
		MSG_REQUEST_LOBBY_LEAVE,///< I'm leaving the lobby

		// Game options, chat, etc
		MSG_SET_ACCEPT,					///< I'm cool with everything as is.
		MSG_MAP_AVAILABILITY,		///< I do (not) have the map.
		MSG_CHAT,								///< Just spouting my mouth off.
		MSG_GAME_START,					///< Hold on; we're starting!
		MSG_GAME_START_TIMER,		///< The game will start in N seconds
		MSG_GAME_OPTIONS,				///< Here's some info about the game.
		MSG_INACTIVE,						///< I've alt-tabbed out.  Unaccept me cause I'm a poo-flinging monkey.

		MSG_REQUEST_GAME_INFO,	///< For direct connect, get the game info from a specific IP Address

		MSG_MAX
	} LANMessageType;

	WideChar name[g_lanPlayerNameLength+1]; ///< My name, for convenience
	char userName[g_lanLoginNameLength+1];	///< login name, for convenience
	char hostName[g_lanHostNameLength+1];		///< machine name, for convenience

	// No additional data is required for REQUEST_LOCATIONS, LOBBY_ANNOUNCE,
	// REQUEST_LOBBY_LEAVE, GAME_START.
	union
	{
		// StartTimer is sent with GAME_START_TIMER
		struct
		{
			Int seconds;
		} StartTimer;

		// GameJoined is sent with REQUEST_GAME_LEAVE
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
		} GameToLeave;

		// GameInfo if sent with GAME_ANNOUNCE
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			Bool inProgress;
			char options[m_lanMaxOptionsLength+1];
			Bool isDirectConnect;
		} GameInfo;

		// PlayerInfo is sent with REQUEST_GAME_INFO for direct connect games.
		struct
		{
			UnsignedInt ip;
			WideChar playerName[g_lanPlayerNameLength+1];
		} PlayerInfo;

		// GameToJoin is sent with REQUEST_JOIN
		struct
		{
			UnsignedInt gameIP;
			UnsignedInt exeCRC;
			UnsignedInt iniCRC;
			char serial[g_maxSerialLength];
		} GameToJoin;

		// GameJoined is sent with JOIN_ACCEPT
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			UnsignedInt gameIP;
			UnsignedInt playerIP;
			Int slotPosition;
		} GameJoined;

		// GameNotJoined is sent with JOIN_DENY
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			UnsignedInt gameIP;
			UnsignedInt playerIP;
			LANAPIInterface::ReturnType reason;
		} GameNotJoined;

		// Accept is sent with SET_ACCEPT
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			Bool isAccepted;
		} Accept;

		// Accept is sent with MAP_AVAILABILITY
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			UnsignedInt mapCRC;	// to make sure we're talking about the same map
			Bool hasMap;
		} MapStatus;

		// Chat is sent with CHAT
		struct
		{
			WideChar gameName[g_lanGameNameLength+1];
			LANAPIInterface::ChatType chatType;
			WideChar message[g_lanMaxChatLength+1];
		} Chat;

		// GameOptions is sent with GAME_OPTIONS
		struct
		{
			char options[m_lanMaxOptionsLength+1];
		} GameOptions;

	};

	// BFME's LANMessage is four bytes longer: RequestLobbyLeave reserves
	// 0x1DC of frame for one where this header needs 0x1D8. LANMessageType and
	// everything the function touches keep their offsets, so the extra bytes
	// are parked at the end.
	char _bfme_lanmessage_tail[4];
};
#pragma pack(pop)


#endif // _LANAPI_H_

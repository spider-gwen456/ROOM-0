
#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <windows.h>
using namespace std;

bool colorsEnabled = true;       //Global variable to enable/disable text colors
bool animationEnabled = true;

string playerName;              //Global variable to store the player's name

// ROOM: 0 access control
bool room0Attempted = false;
bool room0Unlocked = false;

bool basementUnlocked = false;

bool livingRoomEncountered = false;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE); // Handle to the console for setting text colors

void setColor(int color)
{
    if (colorsEnabled)
        SetConsoleTextAttribute(hConsole, color);  // Set the console text color
    else
        SetConsoleTextAttribute(hConsole, 7);
}

void typewriter(string text)
{
    for (char ch : text)  //range-based for loop to iterate through each character in the string
    {
        cout << ch << flush;

        if (animationEnabled)
        {
            this_thread::sleep_for(chrono::milliseconds(35));  // Adjust the speed of the typewriter effect here
        }
    }
}

void narration(string text)
{
    setColor(14);
    typewriter(text);
    setColor(7);
}

void dialogue(string text)
{
    setColor(13);
    typewriter(text);
    setColor(7);
}

void instruction(string text)
{
    setColor(10);
    typewriter(text);
    setColor(7);
}

void important(string text)
{
    setColor(12);
    typewriter(text);
    setColor(7);
}

// Function prototypes
void room1();
void kitchen();
void livingRoom();
void basement();
void room0();
void room0Puzzle();

void bedroomStory();
void kitchenStory();
bool livingRoomStory();
void basementStory();

void endingOne();
void endingTwo();

void roomNavigation(int roomNumber);

// Function to let the player return to the corridor
// Room navigation system
void roomNavigation(int roomNumber)
{
    int choice;

    while (true)
    {
        instruction("\nWhat would you like to do?\n");

        instruction("\n1. Continue exploring this room\n");
        instruction("\n2. Return to the corridor\n");

        instruction("\nEnter your choice: ");

        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice)
        {
            case 1:

                // Call the story of the current room
                switch (roomNumber)
                {
                    case 1:
                        bedroomStory();
                        break;

                    case 2:
                        kitchenStory();
                        break;

                    case 3:
                        if (livingRoomStory())
                        {
                            return;
                        }
                        break;

                    case 4:
                        basementStory();
                        break;
                }

                break;

            case 2:
                narration("\nYou leave the room and return to the corridor...\n");
                return;

            default:
                important("\nInvalid choice! Please try again.\n");
                break;
        }
    }
}


void corridor()
{
    int roomChoice;

    while (true)
    {
        narration("\n================================\n");
        narration("          THE CORRIDOR\n");
        narration("\n================================\n");

        narration("\nYou are standing in a long, dark corridor...");
        narration("\nSeveral doors are lined up along the walls...");
        narration("\nEach door seems to hide something different...\n");
        narration("\nYou look around, searching for an exit.\n");
        narration("\nStrange... there isn't a single door leading out of here.\n");
        narration("\nYou feel a chill run down your spine as you realize that you are trapped...\n");
        narration("\nEvery door seems to lead somewhere inside this place...\n");
        narration("\nBut none of them seem to lead you back home...\n");

        instruction("\nWhere would you like to go?\n");

        instruction("\n1. Original Bedroom");
        instruction("\n2. Kitchen");
        instruction("\n3. Living Room");
        instruction("\n4. Basement");
        instruction("\n5. Room 0");

        instruction("\nEnter your choice: ");

        cin >> roomChoice;
        cin.ignore(1000, '\n');

        switch (roomChoice)
        {
            case 1:
                room1();
                break;

            case 2:
                kitchen();
                break;

            case 3:
                livingRoom();
                break;

            case 4:
                basement();
                break;

            case 5:
                room0Puzzle();
                break;

            default:
                important("\nInvalid choice! Please try again.\n");
                break;
        }
    }
}


void room0Puzzle()
{
    int answer;
    int confirmation;

    // Check whether the puzzle was already solved
    if (room0Unlocked == false)
    {
        // Check whether the player already used their attempt
        if (room0Attempted == true)
        {
            important("\nThe entrance is permanently locked.\n");
            return;
        }

        narration("\nYou approach a strange door...\n");
        important("\nWARNING!\n");
        important("\nThis door is locked with a puzzle. You have only one attempt to solve it.\n");
        important("\nIf you fail, the door will remain locked forever.\n");
        instruction("Press [ENTER] to see the puzzle...");
        cin.get();
        dialogue("\nThere is something written on it...\n");
        cin.get();
        instruction("\n\"To enter ROOM: 0, you must solve this puzzle.\"\n");
        dialogue("\nROOM: 0 !?\n");
        cin.get();
        instruction("\n100 pessimists have spent an afternoon writing on a sheet of paper. On the sheet there are 100 sentences, numbered from 1 to 100.\n");
        instruction("\n The first sentence reads, \" Exactly one sentence on this sheet is false.\"\n");
        instruction("\nThe second sentence reads, \" Exactly two sentences on this sheet are false.\"\n");
        instruction("\nThe Third sentence, \" Exactly three sentences on this sheet are false.\"\n");
        instruction("\nAnd so on...\n");
        instruction("\nExactly one sentence on this sheet is true. Which one is it?\n");
        instruction("\nEnter your answer (1-100): ");


        cin >> answer;
        cin.ignore(1000, '\n');

        // The player gets only one attempt
        room0Attempted = true;

        if (answer == 99)
        {
            room0Unlocked = true;

            narration("\nA strange clicking sound comes from the door...\n");
            narration("\nThe lock slowly opens...\n");

            important("\nROOM: 0 IS NOW UNLOCKED.\n");
        }
        else
        {
            important("\nNothing happens...\n");
            narration("\nThe door now locked forever.\n");
            dialogue("\nI guess I won't be able to enter ROOM: 0...\n");
            dialogue("\nStrange... The puzzle just... disappeared...\n");
            dialogue("\nI wonder what that meant...\n");
            dialogue("\nI guess I'll never know...\n");
            dialogue("\nI should just keep moving...\n");
            return;
        }
    }

    // Ask for confirmation whenever the player approaches the unlocked door
    while (true)
    {
        instruction("\nDo you really want to enter ROOM: 0?\n");

        instruction("\n1. Yes, enter.\n");
        instruction("\n2. No, go back.\n");

        instruction("\nEnter your choice: ");

        cin >> confirmation;
        cin.ignore(1000, '\n');

        switch (confirmation)
        {
            case 1:
                room0();
                return;

            case 2:
                narration("\nYou step away from the strange door...\n");
                return;

            default:
                important("\nInvalid choice! Please try again.\n");
                break;
        }
    }
}


void room0()

{
    narration("\nYou step inside ROOM: 0...\n");
    narration("\nAs you move forward, you find yourself standing in an enormous hallway...\n");

    narration("\nThe hallway stretches far beyond what your eyes can see...\n");

    narration("\nYou slowly turn around to look behind you...\n");

    narration("\nBut the door is gone.\n");

    dialogue("\nWait... what?\n");
    cin.get();
    dialogue("\nWhere did the door go?\n");
    
    narration("\nYou look around, searching for the door...\n");

    narration("\nBut there is nothing...\n");

    narration("\nJust a dark, silent wall...\n");

    narration("\nYou stand there for a moment, trying to make sense of what just happened...\n");

    narration("\nThe hallway is completely silent...\n");

    narration("\nUntil...\n");

    narration("\nYou hear a familiar voice calling ");
    narration(playerName);
    narration(" faintly...\n");

    dialogue("\n...Hello?\n");

    narration("\nA faint voice keeps echoing from somewhere in the distance...\n");

    dialogue("\n...Can you hear me?\n");

    narration("\nBut no one answers...\n");

    dialogue("\n...\n");
    cin.get();

    dialogue("\nOh, god... what am I supposed to do?!\n");
    cin.get();

    dialogue("\nI can't stay here... I wanna go home...\n");
    cin.get();

    narration("\nNo one can hear you. You have no clue where the voice is coming from, and no idea how to get back home...\n");
    narration("\nYou feel a sense of hopelessness creeping in...\n");
    narration("\nBut you know you can't give up. You have to keep moving forward, even if it means facing the unknown...\n");
    narration("\nCome on now, " + playerName + ", you need to find your way out of here...\n");

    dialogue("\n...\n");

    cin.get();
    dialogue("\nI need to find a way out of here... I need to find a way back home...\n");
    cin.get();

    narration("\nYou take a deep breath and start walking down the hallway...\n");
    narration("\nThe voice keeps calling you, but you can't tell where it's coming from...\n");
    narration("\nYou keep moving forward, hoping that you'll eventually find your way back home...\n");
    narration("\nBut the hallway seems to stretch on forever...\n");
    narration("\nAnd the voice keeps calling you, growing fainter and fainter...\n");
    narration("\nUntil it disappears completely...\n");

    narration("\nYou are left alone in the darkness, with only your flashlight to guide you...\n");

    narration("\nBut you keep moving forward, hoping that you'll eventually find your way back home...\n");
    narration("\nAnxious and scared, you continue down the hallway, unsure of what lies ahead...\n");

    narration("\nYour steps grow faster...\n");

    narration("\nYou reach a point in the hallway where you find a grave standing in the middle of the path...\n");
    narration("\nIts name is covered in darkness, making it impossible to read...\n");

    dialogue("\n...\n");
    cin.get();

    dialogue("\nNow whose grave is this?! Have I seen this before?\n");

    narration("\nYou look around for a moment, then turn back towards the grave, examining it carefully...\n");

    dialogue("\nAnd why is the name...\n");
    cin.get();

    important("\n" + playerName + "!!!\n");
    cin.get();

    dialogue("\n...\n");

    narration("\nThe voice feels as though someone has whispered directly into your ear...\n");

    dialogue("\nWho was that?!\n");

    narration("\nYour chest tightens as panic begins to take over...\n");

    dialogue("\nI have to keep moving...\n");

    narration("\nThat's the only thing you can do...\n");
    cin.get();

    narration("\nYou run across the hallway now...\n");

    narration("\nAs you move further away from the grave, something begins to feel... different.\n");

    narration("\nYou can hear your own footsteps echoing through the hallway...\n");

    narration("\nBut there's something else...\n");

    narration("\nAnother set of footsteps...\n");

    narration("\nThey seem to be following yours...\n");

    dialogue("\n...Who's there?\n");

    narration("\nYou suddenly stop walking.\n");

    narration("\nThe footsteps stop too.\n");

    narration("\nYou slowly turn your head, looking behind you...\n");

    narration("\nBut there's no one there.\n");

    dialogue("\nIs someone following me?\n");

    narration("\nYou look towards the walls, then back down the hallway...\n");

    narration("\nNothing.\n");

    narration("\nJust darkness...\n");

    narration("\nYou try to convince yourself that it's only your imagination.\n");

    narration("\nBut as soon as you start walking again, you feel it...\n");

    narration("\nSomething is moving right beside you.\n");

    narration("\nYou can almost feel someone's presence watching you...\n");

    dialogue("\nStop following me...\n");

    narration("\nYour voice echoes through the empty hallway.\n");

    narration("\nYou turn around again, searching desperately for whoever might be there...\n");

    narration("\nBut once again, there's nothing.\n");

    narration("\nYou stand still for a moment, trying to calm yourself down.\n");

    dialogue("\nI need to get out of here...\n");

    narration("\nYou turn forward and continue walking, refusing to look back again.\n");

    narration("\nBut the feeling doesn't go away.\n");

    narration("\nWhatever is following you... it's still there.\n");

    narration("\nAnd then, further ahead, something slowly comes into view...\n");

    narration("\nAnother grave...\n");

    narration("\nYou slowly approach the second grave...\n");

    narration("\nUnlike the first one, this grave seems strangely familiar...\n");

    narration("\nYou raise your flashlight and try to read the name engraved on it...\n");

    narration("\nBut the darkness makes it impossible to see clearly.\n");

    narration("\nYou take a few steps closer...\n");

    narration("\nThe name is barely visible...\n");

    narration("\nGrandpa...\n");

    dialogue("\nNo... this can't be...\n");

    narration("\nYou stand there for a moment, staring at the grave.\n");

    narration("\nA strange feeling settles inside you...\n");

    narration("\nYou don't know why, but you feel as though you have seen this place before.\n");

    narration("\nYou slowly walk past the grave...\n");

    narration("\nAnd then...\n");

    narration("\nSilence.\n");

    narration("\nComplete silence.\n");

    narration("\nThe footsteps you had been hearing are gone.\n");

    narration("\nEven the strange presence beside you seems to have disappeared.\n");

    narration("\nFor a moment, there's nothing but the sound of your own breathing.\n");

    narration("\nBut suddenly...\n");

    narration("\nA distant sound echoes from somewhere deep inside the hallway.\n");

    narration("\nFootsteps...\n");

    narration("\nSomeone is running.\n");

    narration("\nYou turn towards the darkness.\n");

    narration("\nThe footsteps grow louder...\n");

    narration("\nFaster...\n");

    narration("\nCloser...\n");

    dialogue("\nWho's there?!\n");

    narration("\nYour hands begin to tremble as you grip the flashlight tightly.\n");

    narration("\nYou point it towards the approaching sound...\n");

    narration("\nAnd then, through the darkness, you see them.\n");

    narration("\nTwo pairs of eyes.\n");

    narration("\nJust two pairs of eyes staring directly at you.\n");

    narration("\nThey look almost human...\n");

    narration("\nBut something about them feels terribly wrong.\n");

    narration("\nBoth figures are moving towards you.\n");

    dialogue("\nWHAT THE HELL IS THAT?!\n");

    narration("\nYour hands are shaking uncontrollably now.\n");

    narration("\nYou don't wait to find out what they are.\n");

    narration("\nYou turn around and run as fast as you can.\n");

    narration("\nBehind you, the two strange figures continue chasing you.\n");

    narration("\nTheir footsteps grow louder with every passing second.\n");

    narration("\nThey're getting closer...\n");

    narration("\nMuch closer...\n");

    narration("\nYou keep running, barely able to see where you're going.\n");

    narration("\nBut suddenly...\n");

    narration("\nThe hallway begins to change.\n");

    narration("\nThe walls around you seem to shift...\n");

    narration("\nThe endless corridor disappears, and you find yourself inside a room.\n");

    narration("\nYou stop abruptly.\n");

    narration("\nThere's nowhere else to go.\n");

    narration("\nA dead end.\n");

    dialogue("\nNO! NO! PLEASE!\n");

    narration("\nYou desperately search the room for another door...\n");

    narration("\nYou look around, searching for even the smallest opening.\n");

    narration("\nBut there's nothing.\n");

    narration("\nNo exit.\n");

    narration("\nNo way out.\n");

    dialogue("\nSOMEBODY HELP ME!\n");

    narration("\nYour voice breaks as you begin to cry.\n");

    dialogue("\nPLEASE! GET ME OUT OF HERE!\n");

    narration("\nBut no one answers.\n");

    narration("\nThe footsteps stop.\n");

    narration("\nYou slowly turn around...\n");

    narration("\nThey're here.\n");

    narration("\nThe two figures have finally reached you.\n");

    narration("\nYou step backwards, trembling with fear.\n");

    narration("\nWith whatever courage you have left, you raise your flashlight towards them.\n");

    narration("\nThe light falls directly on their faces...\n");

    narration("\nAnd you freeze.\n");

    narration("\nYour breathing stops for a moment.\n");

    narration("\nYou know those faces...\n");

    narration("\nYou have seen them before.\n");

    narration("\nIt's them...\n");

    narration("\nYour grandparents.\n");

    narration("\nBut something is terribly wrong.\n");

    narration("\nTheir faces look distorted, almost as if their features have been twisted into unfamiliar shapes.\n");

    narration("\nTheir eyes are completely white.\n");

    narration("\nNot a trace of colour in them.\n");

    narration("\nBoth of them look at you with deeply sorrowful expressions.\n");

    narration("\nThey don't move.\n");

    narration("\nThey simply stand there, staring at you.\n");

    narration("\nYou remain frozen, unable to understand what you're seeing.\n");

    narration("\nAnd then, one of them finally speaks...\n");

    important("\nDo you recognize us?\n");

    dialogue("\n...\n");

    
        int recognitionChoice;

        while (true)
        {
            instruction("\n1. Yes, I recognize you.\n");
            instruction("\n2. No, I don't know you.\n");
            instruction("\nEnter your choice: ");

            cin >> recognitionChoice;
            cin.ignore(1000, '\n');

            if (recognitionChoice == 1)
            {
                dialogue("\nYes... I recognize you...\n");

                narration("\nYou slowly lower your flashlight, still unable to believe what you're seeing.\n");

                narration("\nThe two figures remain silent.\n");

                narration("\nTheir sorrowful expressions don't change, but something in their eyes seems different now.\n");

                dialogue("\nGrandma...? Grandpa...?\n");

                narration("\nNeither of them answers.\n");

                break;
            }
            else if (recognitionChoice == 2)
            {
                narration("\nFor a moment, neither of them moves.\n");

                narration("\nThen, their faces begin to change.\n");

                narration("\nTheir expressions grow even more sorrowful...\n");

                narration("\nAnd suddenly, they begin to cry.\n");

                dialogue("\nLIAR...\n");

                dialogue("\nWhy would you lie to us...?\n");

                narration("\nTheir voices tremble as they speak.\n");

                narration("\nYou stare at them, unable to say anything.\n");

                narration("\nTheir crying fills the room...\n");

                narration("\nYou can't bear to watch them like this anymore.\n");

                dialogue("\nYes... I recognize you...\n");

                dialogue("\nI'm sorry...\n");

                narration("\nYou lower your head, unable to meet their eyes.\n");

                break;
            }
            else
            {
                important("\nInvalid choice! Please try again.\n");
            }
        }

        // COMMON SCENE GOES HERE

        narration("\n...\n");

        narration("\nNeither of them says another word.\n");

        narration("\nThe room falls completely silent.\n");

        narration("\nYou slowly look around, trying to understand what is happening.\n");

        narration("\nSuddenly, a strange sound comes from the walls...\n");

        narration("\nA faint creaking noise echoes through the room.\n");

        narration("\nYou take a step backwards as the walls begin to shift.\n");

        narration("\nThe darkness surrounding you slowly begins to fade.\n");

        narration("\nThe cold, unfamiliar room starts changing...\n");

        narration("\nThe walls become familiar.\n");

        narration("\nThe furniture begins to take shape.\n");

        narration("\nA familiar bed...\n");

        narration("\nAn old cupboard...\n");

        narration("\nA small table beside the window...\n");

        narration("\nYou recognize this place.\n");

        dialogue("\nWait... this is...\n");

        narration("\nIt's your grandparents' old bedroom.\n");

        narration("\nThe room looks exactly as you remember it from your childhood.\n");

        narration("\nYou slowly turn towards them.\n");

        narration("\nTheir distorted faces begin to change.\n");

        narration("\nTheir features gradually return to normal...\n");

        narration("\nThe whiteness in their eyes disappears.\n");

        narration("\nAnd standing before you are the grandparents you remember.\n");

        narration("\nNo distortion...\n");

        narration("\nNo frightening expressions...\n");

        narration("\nJust them.\n");

        narration("\nYou stare at them for a few seconds, unable to hold back your emotions anymore.\n");

        narration("\nYour eyes fill with tears as you rush towards them...\n");

        narration("\nYou wrap your arms around them and begin to cry.\n");

        dialogue("\nI missed you both so much...\n");

        dialogue("\nYou have no idea how much I wanted to see you again...\n");

        narration("\nYou hold them tightly, afraid that they might disappear again.\n");

        dialogue("\nEverything has changed since you left...\n");

        dialogue("\nNothing feels the same anymore. Everyone at home has changed so much...\n");

        dialogue("\nI don't know how to live with this emptiness. I wish you could come back and stay with me...\n");

        narration("\nGrandma gently places her hand on your head.\n");

        cin.get();

        dialogue("\nGrandma: Oh, my sweet child... we've missed you too.\n");

        dialogue("\nGrandma: But you cannot spend your entire life waiting for the past to return.\n");

        narration("\nGrandpa gently holds your shoulder and looks into your eyes.\n");

        cin.get();

        dialogue("\nGrandpa: Listen to me, child. You still have a life waiting for you.\n");

        dialogue("\nGrandpa: You have to live, even when we're not beside you.\n");

        dialogue("\nGrandpa: Carry our memories with you, but don't let them stop you from making new ones.\n");

        narration("\nYou wipe your tears, but you still don't want to let them go.\n");

        dialogue("\nBut how am I supposed to do that without you?\n");

        cin.get();

        dialogue("\nGrandma: By remembering that everything we ever wanted was to see you happy.\n");

        dialogue("\nGrandma: We may not be beside you anymore, but our love will always be a part of you.\n");

        dialogue("\nGrandpa: Don't turn your memories into a place you can never leave. Let them give you the strength to keep going.\n");

        narration("\nThey both gently embrace you.\n");

        cin.get();

        dialogue("\nGrandma: Now it's time to go back, sweetheart.\n");

        dialogue("\nGrandpa: Your parents are waiting for you. Your family, your friends... everyone is worried about you.\n");

        dialogue("\nNo one cares about me, grandpa...\n");

        dialogue("\nThey do, my dear... Everyone does...\n");
        dialogue("\nThey're just a little bad at showing it sometimes.\n");

        narration("\nYou slowly look at them, tears still running down your face.\n");
        cin.get();

        dialogue("\nGrandpa: Everyone is waiting for you, my dear... You need to wake up... Trust me child, this isn't where you're meant to stay.\n");

        dialogue("\nPlease... don't make me leave you again...\n");
        cin.get();

        dialogue("\nI don't wanna go... I don't wanna go, grandma... Please... Please... I don't wanna... \n");

        narration("\nGrandma gently wipes your tears.\n");

        dialogue("\nGrandma: You aren't leaving us behind. You'll carry us in every little thing you do.\n");

        dialogue("\nGrandpa: You are our sweet child... Don't let the past destroy your present anymore.\n");

        narration("\nGrandpa gives you one final, gentle smile.\n");

        dialogue("\nGrandpa: Good bye, our sweet child... go live for us...\n");

        narration("\nTheir figures slowly begin to fade...\n");

        narration("\nYou reach out towards them.\n");
        
        dialogue("\nNo, please...\n");

        narration("\nBut the room begins to disappear.\n");

        narration("\nEverything turns white...\n");

        cin.get();

        // THE FINAL SCENE

        narration("\n...\n");

        narration("\nA bright white light slowly comes into focus.\n");
        narration("\nYou blink several times, trying to adjust your eyes.\n");
        narration("\nThe unfamiliar ceiling above you makes you feel confused.\n");
        narration("\nYou slowly turn your head.\n");
        narration("\nA hospital room...\n");

        narration("\nYour mother is sitting beside your bed.\n");
        narration("\nYour father is standing near the window.\n");
        narration("\nA few familiar faces turn towards you.\n");
        narration("\nYour friends...\n");

        narration("\nFor a moment, nobody moves.\n");

        dialogue("\nMom: Oh my God... You're awake!\n");

        narration("\nYour mother quickly approaches you and holds your hand.\n");

        dialogue("\nMom: Can you hear me, sweetheart?\n");
        dialogue("\n...Mom?\n");
        cin.get();

        dialogue("\nDad: Easy. Don't try to move just yet.\n");

        narration("\nYou look from one face to another, trying to understand where you are.\n");

        dialogue("\nWhat...??\n");
        cin.get();

        narration("\nYour parents exchange a worried glance.\n");

        dialogue("\nMom: You're in the hospital, my child.\n");
        cin.get();
        dialogue("\nHospital...?\n");
        cin.get();
        narration("\nYour voice is weak and confused.\n");
        narration("\nYou look around the room once again, as if expecting something to make sense.\n");

        dialogue("\nFriend: You scared us so much...\n");
        dialogue("\nFriend: We were all waiting for you.\n");
        cin.get();
        dialogue("\nWaiting...?\n");
        cin.get();
        narration("\nYour father pulls a chair closer to the bed.\n");

        dialogue("\nDad: You've been in a coma... for two weeks," + playerName + ".\n");

        narration("\nYou stare at him.\n");
        narration("\nTwo weeks?\n");
        narration("\nYou try to process his words, but your thoughts feel scattered.\n");

        dialogue("\nTwo weeks...?\n");
        cin.get();
        narration("\nYour mother nods, gently squeezing your hand.\n");

        dialogue("\nMom: Yes, sweetheart. Two whole weeks.\n");
        dialogue("\nMom: We were so worried about you.\n");
        cin.get();
        narration("\nYou remain silent.\n");
        narration("\nYour family watches you carefully, waiting for you to say something.\n");
        narration("\nBut you don't know what to say.\n");
        cin.get();
        narration("\nYour eyes slowly drift towards the window.\n");
        narration("\nThe sunlight...\n");
        narration("\nThe quiet room...\n");
        narration("\nThe familiar voices around you...\n");
        cin.get();
        narration("\nFragments of memories begin to return.\n");
        narration("\nAn endless hallway...\n");
        narration("\nTwo familiar graves...\n");
        narration("\nA room from your childhood...\n");
        narration("\nAnd two people you had missed for so long.\n");
        cin.get();
        narration("\nYou slowly close your eyes for a moment.\n");

        narration("\nIt was a dream...\n");

        narration("\nJust a dream.\n");

        narration("\nBut somehow, it felt more real than anything you could explain.\n");

        narration("\nYou open your eyes again.\n");
        narration("\nYour mother is still holding your hand.\n");

        dialogue("\nMom: Don't worry. You're safe now.\n");

        narration("\nYou give her a small nod.\n");

        dialogue("\nI'm okay, Mom...\n");

        narration("\nYour mother looks relieved, though she still seems worried.\n");

        dialogue("\nFriend: We'll make sure you don't have to deal with everything alone this time.\n");

        narration("\nYou look at your friends and manage a faint smile.\n");

        dialogue("\nThank you... all of you.\n");

        narration("\nYour father gently places a hand on your shoulder.\n");

        dialogue("\nDad: Just focus on getting better. Everything else can wait.\n");
        cin.get();

        narration("\nYou look towards the window again.\n");
        narration("\nFor a brief moment, you remember your grandparents' final words.\n");

        narration("\nYou can still hear your grandfather's final words in your mind...\n");

        important("\nGood bye, our sweet child... go live for us...\n");

        narration("\nYou lower your gaze and take a quiet breath.\n");
        cin.get();

        narration("\nYou still miss your childhood.\n");
        narration("\nYou still miss the people who were once a part of it.\n");
        narration("\nAnd you know you always will.\n");
        cin.get();

        narration("\nBut perhaps moving forward doesn't mean leaving those memories behind.\n");
        narration("\nPerhaps it simply means making room for new ones.\n");
        cin.get();

        narration("\nYour family stays beside you as you begin to recover.\n");
        narration("\nAnd for once, you allow yourself to accept their care.\n");
        cin.get();

        narration("\nThe past remains a part of you...\n");
        narration("\nBut your story doesn't end there.\n");
        cin.get();

        narration("\nYou turn towards the people sitting beside you.\n");
        narration("\nAnd this time, you choose to be present.\n");
        cin.get();

        // FINAL MESSAGE TO THE PLAYER

        narration("\n...\n");

        important("\n" + playerName + "...\n");

        narration("\nChildhood really is a beautiful thing, isn't it?\n");

        narration("\nThose carefree days, the familiar faces, the little moments that once seemed so ordinary...\n");

        narration("\nYou miss them more than words could ever explain.\n");

        narration("\nAnd sometimes, you wish you could return to those days, even if just for a little while.\n");

        narration("\nWe understand...\n");

        narration("\nWe know how deeply you miss them.\n");

        narration("\nBut listen carefully...\n");

        narration("\nYou cannot spend the rest of your life looking back, wishing things were the way they used to be.\n");

        narration("\nThe past has given you memories to cherish, not a place to hide from the present.\n");

        narration("\nThere are still dreams waiting to be fulfilled...\n");

        narration("\nPlaces you haven't seen...\n");

        narration("\nPeople you haven't met...\n");

        narration("\nAnd moments you haven't lived yet.\n");

        narration("\nSo take your time. Heal. Grow. Make mistakes. Laugh again.\n");

        narration("\nTake care of the people who care about you, and most importantly, learn to take care of yourself.\n");

        narration("\nYou deserve to live a life of your own.\n");

        narration("\nYou don't have to become who you were before. You only have to give yourself a chance to become who you are meant to be.\n");

        narration("\nCarry your memories with you, " + playerName + "...\n");

        narration("\nBut don't forget to make new ones.\n");

        important("\nYOUR STORY IS STILL BEING WRITTEN...\n");
        cin.get();

        important("\nTHE END.\n");

        exit(0);

}


void openingScene ()
 {
    int sceneChoice;
    int decision1;
    narration("\nA quiet evening...\n");
    narration("\nYou're sitting alone on the rooftop, watching the sun slowly disappear beyond the horizon.\n");
    narration("\nYou can feel the weight of the hot cup of tea resting between your hands.\n");
    narration("\nAnd then there's the weight of all those thoughts wandering through your mind.\n");
    narration("\nAND...\n");
    narration("\nThe weight of the sadness sitting quietly in your heart.\n");
    narration("\nYou take another sip of your tea.\n");
    narration("\nSomehow it feels different now...\n");
    narration("\nHeavy, isn't it?\n"); 
    // Player responds quietly
    dialogue("\nYes... it is.\n");

    // Wait for the player to read the current scene
    instruction("\n[ENTER]\n");
    cin.get();

    dialogue("\n*sigh*... I miss those times\n");
    dialogue("\nWhen I used to LIVE... not barely survive like this.\n");
    dialogue("\nWhen the people who genuinely loved me were still here...\n");
    narration("\nThe sunset before you slowly begins to blur.\n");
    dialogue("\nI miss you, Grandma...\n");
    dialogue("\nI miss you too, Grandpa...\n");
    dialogue("\nWhy did you guys love me so much if you had to leave me here like this?!\n");
    dialogue("\nWhy...!?\n");
    dialogue("\nOh, gosh... I can't take this anymore...\n");

    instruction("\n[ENTER]\n");
    cin.get();
    
    dialogue("\nI should just... get some sleep...\n");
    narration("\nYou go downstairs. Your mother isn't there, so you head straight to your room and lie down on your bed.\n");
    narration("\nYou close your eyes gently...\n");

     instruction("\n[ENTER]\n");
     cin.get();

    narration("\nYou see her smiling, alive and well, your Grandma.\n");
    narration("\nYou see your grandpa too...\n");
    narration("\nYour old home, your happy family, all of them...\n");
    narration("\nNo fights, no arguments, no toxicity, no pain...\n");
    narration("\nYou feel the warmth of their love. You feel so safe...\n");
    narration("\nYou wanted to hug them so badly and never let go...\n");
    narration("\nBut as you reached out to them... they slowly faded away...\n");
    narration("\nDarkness slowly crept in, and you feel yourself falling into a deep sleep...\n");
    narration("\nA voice from nowhere in the darkness calls out to you...\n");
    instruction("\n"+ playerName + "!\n");
    cin.get();
    instruction("\n"+ playerName + "!\n");
    cin.get();
    important("\nWake up, " + playerName + "!\n");

    instruction("\n[ENTER]\n");
     cin.get();

     // Ask the player to make their first decision
     narration("\nWhose voice is this? It's getting LOUDER...\n");

    instruction("\nWhat could you possibly do, " + playerName + "?\n");

    while (true)
        {
             // Display the choices
             instruction("\n1. Wake up.\n");
             instruction("\n2. Pretend you can't hear it.\n");

             // Get the player's decision
              instruction("\nEnter your choice: ");
             cin >> sceneChoice;
             cin.ignore(1000, '\n');

             switch (sceneChoice)
                 {
                    case 1:
                         // Player finally chooses to wake up
                          narration("\nYou struggle to open your eyes...\n");
                          narration("\nThe voice has now faded away, leaving you surrounded by deep darkness...\n");
                          narration("\nWAIT...\n");
                          narration("\nYou're not in your room anymore...\n");
                          narration("\nWhere are you?...\n");

                          dialogue("\nWhat!?\n");
                          dialogue("\nWhere am I?...\n");
                          dialogue("\nWhat happened to my room?...\n");

                          narration("\nYou look around in panic. It's an old room that feels familiar in the most uncomfortable way possible...\n");

                          dialogue("\nHELLO!?\n");
                          cin.get();
                          dialogue("\nMOM!?\n");
                          dialogue("\nDAD!?\n");
                          cin.get();
                          dialogue("\nWhere are you guys!? Where am I?...\n");
                          cin.get();
                          narration("\nSilence... No one answers you. You feel a cold breeze brushing against your skin...\n");
                          narration("\nAnd then you get the unsettling feeling that someone is watching you...\n");
                          narration("\nYou are NOT safe here...\n");
                          cin.get();
                          important("\nYou need to get out of here, " + playerName + "!\n");
                          cin.get();
                          dialogue("\n...\n");
                          cin.get();
                          dialogue("\nI need to find a way out of here... I need to find a way back home...\n");
                          cin.get();
                         // First decision inside the unfamiliar room
                         while (true)
                         {
                            narration("\n1. Search the room for clues.\n");
                            narration("\n2. Try to find a way out.\n");

                            instruction("\nEnter your choice: ");
                            cin >> decision1;

                            // Clear the leftover ENTER key
                            cin.ignore(1000, '\n');

                            switch (decision1)
                            {
                               case 1:

                                     narration("\nYou search the room for clues...\n");
                                     narration("\nYou find a diary on the table beside the bed you were lying on...\n");

                                     dialogue("\nThis diary looks old... but it seems like someone has been writing in it recently...\n");

                                     narration("\nYou open the diary and start reading...\n");
                                     narration("\nAll the pages are there, but the words are all scratched out, except for the last page...\n");

                                     narration("\nYou read the last page...\n");

                                       important("\nTODAY, YOU HAVE A CHOICE... " + playerName + ", YOU MUST CHOOSE YOUR PATH WISELY!\n");

                                     cin.get();

                                     dialogue("\n...\n");
                                      cin.get();

                                      dialogue("\nWhat does this mean?...\n");
                                      cin.get();

                                     narration("\nYou notice a small note tucked in the diary...\n");
                                     narration("\nYou open the note and read it...\n");

                                      dialogue("\n\"903472\" ... What does this mean?...\n");
                                     cin.get();

                                     narration("\nThere's a flashlight on the table too. You should take it with you...\n");
                                     cin.get();

                                     dialogue("\nI need to find a way out of here... I need to find a way back home...\n");
                                     cin.get();

                                     narration("\nYou rush towards the door...\n");
                                     narration("\nIt's old and rusty, but you manage to open it...\n");
                                     narration("\nYou step outside and find yourself in a long corridor...\n");
                                      narration("\nThe corridor is dark and eerie, with flickering lights... Dead silence...\n");

                                     narration("\nYou remember the flashlight you picked up. You might need it...\n");
                                     cin.get();

                                      narration("\nGo ahead, " + playerName + ", you need to find a way out of here...\n");
                                        cin.get();

                                        dialogue("\nI'm scared...\n");
                                     cin.get();

                                        dialogue("\nWhat should I do?...\n");
                                        cin.get();

                                     dialogue("\nI see rooms here... maybe I should check them out...\n");
                                     cin.get();

                                     break;

                                     case 2:

                                        // We'll add the second storyline later
                                         narration("\nYou rush towards the door...\n");
                                         narration("\nIt's old and rusty, but you manage to open it...\n");
                                         narration("\nYou step outside and find yourself in a long corridor...\n");
                                         narration("\nThe corridor is dark and eerie, with flickering lights... Dead silence...\n");

                                         narration("\nYou notice a flashlight lying on the floor...\n");
                                         dialogue("\nA flashlight? I should pick it up. I might need it...\n");
                                         cin.get();

                                          narration("\nGo ahead, " + playerName + ", you need to find a way out of here...\n");
                                          cin.get();

                                         dialogue("\nI'm scared...\n");
                                         cin.get();

                                            dialogue("\nWhat should I do?...\n");
                                            cin.get();

                                         dialogue("\nI see rooms here... maybe I should check them out...\n");
                                         cin.get();
                                            

                                     break;

                                     default:

                                        important("\nInvalid choice! Please try again.\n");

                                        continue;  // Return to the choices
                                    }
                                break;  // Exit the inner loop after a valid choice
                           }
                    break;

                    case 2:
                            narration("\nYou try to ignore the voice...\n");
                            narration("\nBut it gets so loud you can't ignore it anymore...\n");
                            narration("\nMaybe you should make a better decision.\n");
                            important("\nWake up, " + playerName + "!\n");

                             // Return to the choices
                            continue;

                     default:
                             important("\nInvalid choice! Please try again.\n");
                             continue;
                  }
                corridor();
             // Exit the loop after choice 1
             break;
        }
  }

 

void startGame()
{
    // Display loading messages
    instruction("\nStarting game...\n");
    instruction("\nLoading memories...\n");
    instruction("\nLoading emotions...\n");
    instruction("\nLoading dreams...\n");

    // Ask for the player's name
    instruction("\nBefore we begin, what should we call you?\n");

    instruction("\n(You can use your real name or a nickname to make this experience feel personal.)\n");

    // Get the player's name
    instruction("\nEnter your name: ");
    cin >> playerName;
    instruction("\nWelcome, " + playerName + "!\n");

    // Clear the leftover ENTER key from the input buffer
    cin.ignore(1000, '\n');

    // Wait for the player to continue
    instruction("\n[ENTER]\n");
    cin.get();

    important("\n========== GAME INSTRUCTIONS ==========\n");

    narration("\nThis game is a work of fiction.\n");

    narration("\nYour decisions influence the storyline and determine how your journey unfolds.\n");

    narration("\nChoose carefully. Some decisions may lead to different endings.\n");

    narration("\nRoom 0 is a secret room with its own storyline and a separate ending.\n");

    narration("\nExplore your surroundings carefully. Not everything is as it seems.\n");

    important("\nRemember: Every choice has a consequence.\n");

    instruction("\nPress ENTER to continue...");

    cin.get();

    system("cls");

    // Call the opening scene function
    openingScene();
}

 void settings()
{
    int settingChoice;

    while (true)
    {
        system("cls");

        cout << "\n========== SETTINGS ==========\n";

        cout << "\n1. Text Colours: "
             << (colorsEnabled ? "ON" : "OFF");

        cout << "\n2. Text Animation: "
             << (animationEnabled ? "ON" : "OFF");

        cout << "\n3. Back to Main Menu";

        cout << "\n\nEnter your choice: ";
        cin >> settingChoice;

        switch (settingChoice)
        {
            case 1:
                colorsEnabled = !colorsEnabled;
                break;

            case 2:
                animationEnabled = !animationEnabled;
                break;

            case 3:
                return;

            default:
            // Invalid choices return the player to the options
            important("\nInvalid choice! Please try again.\n");
            continue;
        }
    }
}


// ============================================================
// ROOM STORY FUNCTIONS
// ============================================================

void bedroomStory()
{
    narration("\nYou look around the room...\n");

    narration("\nThis is your original room...\n");

    narration("\nThe very same room where you first woke up.\n");

    narration("\nYou notice a diary lying on the table.\n");

    narration("\nYou pick it up and begin turning its pages...\n");

    narration("\nAll the pages seem to have been scratched out, except the last one.\n");

    narration("\nYou read the final page...\n");

    important("\nTODAY, YOU HAVE A CHOICE... ");
    important(playerName + ", YOU MUST CHOOSE YOUR PATH WISELY!\n");

    narration("\nYou turn the diary around and notice a small note tucked inside it.\n");

    narration("\nYou open the note...\n");

    important("\n903472\n");

    narration("\nYou stare at the numbers, trying to understand their meaning...\n");

    narration("\nCould this be the code to something?\n");

    narration("\nYou carefully put the diary back on the table.\n");
}


void kitchenStory()
{
    narration("\nYou enter the kitchen...\n");

    narration("\nEverything seems familiar, almost as if nothing has changed.\n");

    narration("\nYou notice a faint smell of freshly made tea.\n");

    narration("\nFor a moment, it reminds you of home...\n");

    narration("\nSuddenly, you hear voices coming from somewhere nearby.\n");

    dialogue("\nA voice: Did you finish your work?\n");

    dialogue("\nAnother voice: Not yet. I'll do it in a while.\n");

    narration("\nThe conversation sounds completely normal...\n");

    narration("\nAs if someone is casually talking in the next room.\n");

    narration("\nYou turn towards the doorway, but nobody is there.\n");

    narration("\nYou slowly look back at the kitchen table...\n");

    narration("\nThere are two cups of tea on it.\n");

    narration("\nOne of them is still warm.\n");

    narration("\nYou are certain there was nobody here when you entered.\n");

    important("\nSomething isn't right...\n");

    dialogue("\nI should just... get out of here...\n");
}


void endingOne()
{

    narration("\nClone: You can't be serious...\n");

    dialogue("\nClone: After everything I've shown you?\n");

    narration("\nYou slowly step away from the clone.\n");
    cin.get();

    dialogue("\nYou: This isn't where I belong.\n");

    dialogue("\nYou: These memories may be precious, but I cannot live inside them forever.\n");
    cin.get();

    narration("\nThe clone's smile slowly disappears.\n");

    narration("\nYour grandparents remain motionless behind him.\n");

    narration("\nThe television begins making a faint buzzing sound.\n");

    narration("\nThe room starts fading away...\n");
    cin.get();

    important("\nClone: No, " + playerName + "!!\n");
    cin.get();

    dialogue("\nTHIS IS JUST A DREAM\n");
    cin.get();

    narration("\nThe clone stands with a blank expression for a while as you shout at it, & then... smiled faintly.\n");
    cin.get();

    narration("\nYou look at your grandparents whose smiles are now faded away.\n");

    dialogue("\nI'm sorry...\n");
    cin.get();

    dialogue("\nBut I need to go back home...\n");
    cin.get();

    dialogue("\nIcan't stay here forever...\n");
    cin.get();

    dialogue("\nClone:...\n");
    cin.get();

    dialogue("\nClone: You'll come back...\n");
    cin.get();

    dialogue("\nClone: You always do.\n");
    cin.get();

    narration("\nEverything turns completely dark.\n");

    important("\nENDING 1: THE AWAKENING\n");

        // THE PLAYER WAKES UP FROM THE COMA

        narration("\n...\n");

        narration("\nA sudden gasp breaks the silence.\n");
        narration("\nYour eyes fly open.\n");
        narration("\nYou struggle to understand what is happening.\n");

        dialogue("\nWhere... am I?!\n");

        narration("\nYour breathing becomes unsteady as you look around.\n");
        narration("\nA bright hospital room surrounds you.\n");
        narration("\nSeveral familiar faces are staring at you in disbelief.\n");

        dialogue("\nMom: OH MY GOD! " + playerName + "!\n");

        narration("\nYour mother quickly rushes towards your bed.\n");
        narration("\nYour father approaches, followed by your friends.\n");

        dialogue("\nMom: You're awake! You're finally awake!\n");

        narration("\nYou look at them, still confused.\n");
        narration("\nFor a moment, you cannot believe what you are seeing.\n");

        dialogue("\nYou... you're all here?\n");

        dialogue("\nDad: Yes, we're here. You're safe.\n");

        narration("\nYou look around once again.\n");
        narration("\nYour family...\n");
        narration("\nYour friends...\n");
        narration("\nEveryone you recognize is standing beside you.\n");

        dialogue("\nI... I thought I would never see you again...\n");

        narration("\nYour mother's eyes fill with tears.\n");

        dialogue("\nMom: Don't scare us like that ever again.\n");

        narration("\nYou slowly reach for her hand.\n");
        narration("\nA wave of relief washes over you.\n");

        dialogue("\nI'm here... I'm really here...\n");

        narration("\nYour father gently places a hand on your shoulder.\n");

        dialogue("\nDad: You've been in a coma for two weeks. We were waiting for you.\n");

        narration("\nTwo weeks...\n");
        narration("\nYou try to process his words.\n");
        narration("\nBut right now, all that matters is that you're awake.\n");

        dialogue("\nThank God... I'm back.\n");

        narration("\nYour friends exchange relieved smiles.\n");

        dialogue("\nFriend: We missed you so much.\n");

        narration("\nYou manage a faint smile.\n");
        narration("\nFor the first time in what feels like forever, you feel grateful just to be here.\n");
        cin.get();

        // FINAL MESSAGE TO THE PLAYER

        narration("\n...\n");

        important("\n" + playerName + "...\n");

        narration("\nLife doesn't always go the way we hope it will.\n");
        narration("\nSometimes, the past feels easier to return to than the future feels to face.\n");
        cin.get();

        narration("\nBut we have to carry on.\n");
        narration("\nNo matter how difficult the road ahead may seem.\n");
        cin.get();

        narration("\nThere are still memories to make, dreams to chase, and a life waiting to be lived.\n");
        cin.get();

        narration("\nYou cannot change yesterday...\n");
        narration("\nBut you still have a tomorrow.\n");
        cin.get();

        important("\nYou made the right choice, " + playerName + ".\n");
        cin.get();

        narration("\nNow, go live your story.\n");
        cin.get();

        important("\nYOUR STORY IS STILL BEING WRITTEN...\n");

        cin.get();

        important("\nTHE END.\n");


    exit(0);
}
    
void endingTwo()
{
    // THE CLONE DISAPPEARS

    narration("\nThe clone smiles at you.\n");
    dialogue("\nClone: I knew you'd choose to stay.\n");
    dialogue("\nClone: You can finally be happy here.\n");

    narration("\nThe clone slowly steps backwards.\n");
    narration("\nHis figure begins fading into the darkness.\n");

    dialogue("\nClone: Enjoy your time, " + playerName + ".\n");

    narration("\nAnd then... he disappears.\n");
    cin.get();

    // =========================
    // DAY ONE - THE PERFECT DAY
    // =========================

    important("\nDAY ONE\n");

    narration("\n...\n");

    narration("\nYour grandmother walks into the room carrying a plate of freshly baked cookies.\n");

    dialogue("\nGrandma: Look what I made for you!\n");

    dialogue("\nYou: Grandma! You still remember my favourite!\n");

    dialogue("\nGrandma: How could I ever forget, sweetheart?\n");

    narration("\nYou take a cookie and sit beside your grandparents.\n");
    narration("\nThe television plays quietly in the background.\n");

    dialogue("\nYou: I wish I could stay like this forever.\n");

    dialogue("\nGrandpa: Then enjoy every moment, my child.\n");

    narration("\nYou begin telling them about your life.\n");
    narration("\nThe difficult days, the arguments, and everything you wished someone had understood.\n");

    dialogue("\nYou: Sometimes, I just wanted someone to listen.\n");

    narration("\nYour grandmother gently holds your hand.\n");

    dialogue("\nGrandma: We're here now. Don't worry about anything.\n");

    narration("\nYou spend the rest of the evening watching television and talking with them.\n");
    narration("\nEventually, you fall asleep feeling peaceful.\n");
    cin.get();
    // =========================
    // DAY TWO - SOMETHING IS WRONG
    // =========================

    important("\nDAY TWO\n");

    narration("\n...\n");

    narration("\nYou slowly open your eyes.\n");
    narration("\nSunlight enters through the window.\n");

    dialogue("\nGrandma: Wake up, sweetheart! I've made something for you.\n");

    narration("\nYou look towards the table.\n");
    narration("\nThe same plate of cookies is waiting there.\n");

    dialogue("\nYou: Wait... didn't we do this yesterday?\n");

    dialogue("\nGrandma: Look what I made for you!\n");

    narration("\nYou stare at her for a moment.\n");

    dialogue("\nYou: Grandma, I want to ask you something.\n");

    dialogue("\nGrandma: Then eat as many as you like, sweetheart.\n");

    narration("\nYou look towards your grandfather.\n");

    dialogue("\nYou: Grandpa, do you remember what we talked about yesterday?\n");

    dialogue("\nGrandpa: You don't have to worry about anything here.\n");

    narration("\nYou become quiet.\n");
    narration("\nThe television is playing the same programme.\n");
    narration("\nThe same conversation...\n");
    narration("\nThe same expressions...\n");

    dialogue("\nYou: That's strange...\n");

    narration("\nYou try to convince yourself that it is just a coincidence.\n");
    narration("\nYou spend the rest of the day with them again.\n");

    narration("\nAnd eventually, you fall asleep.\n");
    cin.get();

    // =========================
    // DAY THREE - THE LOOP
    // =========================

    important("\nDAY THREE\n");

    narration("\n...\n");

    narration("\nYou open your eyes.\n");

    narration("\nThe sunlight enters through the same window.\n");
    narration("\nThe television is playing the same programme.\n");

    narration("\nYour grandmother enters the room.\n");

    dialogue("\nGrandma: Wake up, sweetheart! I've made something for you.\n");

    narration("\nShe places the plate of cookies on the table.\n");

    dialogue("\nYou: No...\n");

    narration("\nYou look at the plate.\n");
    narration("\nThe exact same cookies.\n");
    narration("\nThe exact same arrangement.\n");

    dialogue("\nYou: Please... say something different.\n");

    dialogue("\nGrandma: Look what I made for you!\n");

    narration("\nYou slowly step away.\n");

    dialogue("\nYou: STOP! CAN'T YOU HEAR ME?!\n");

    narration("\nYour grandfather turns towards you.\n");

    dialogue("\nGrandpa: You don't have to worry about anything here.\n");

    narration("\nYou look at them.\n");
    narration("\nTheir smiles never change.\n");
    narration("\nTheir eyes never leave you.\n");

    dialogue("\nYou: This isn't real...\n");

    narration("\nThe television suddenly goes silent.\n");

    narration("\nFor a brief moment, nobody moves.\n");

    dialogue("\nYou: I want to wake up...\n");

    narration("\nYou begin to understand what you have done.\n");

    dialogue("\nYou: I should have chosen to wake up...\n");

    narration("\nYour eyes fill with tears.\n");

    dialogue("\nYou: I just wanted one more day with you...\n");

    narration("\nYour grandparents continue smiling.\n");

    dialogue("\nYou: I didn't know I'd lose everything else...\n");

    narration("\nYou look around desperately.\n");

    dialogue("\nYou: Please... I want to go home.\n");

    narration("\nBut the room remains unchanged.\n");

    narration("\nThe television turns on again.\n");
    narration("\nThe same programme begins playing.\n");

    narration("\nThe day starts over.\n");
    cin.get();

    // =========================
    // TWO YEARS LATER - REALITY
    // =========================

    important("\nTWO YEARS LATER...\n");

    narration("\nA quiet hospital room.\n");
    narration("\nA patient lies asleep on a hospital bed.\n");

    narration("\nIt has been two years since " + playerName + " fell into a coma.\n");

    narration("\nYour friends stopped visiting a long time ago.\n");
    narration("\nYour siblings have become busy with their own lives.\n");
    narration("\nYour parents continue their daily lives, still carrying the hope that you might wake up one day.\n");

    narration("\nAnd here you are...\n");
    narration("\nStill lying in that hospital bed.\n");
    narration("\nStill trapped in a dream.\n");

    narration("\nSomewhere inside your mind, the same three days continue repeating.\n");

    // FINAL MESSAGE

    narration("\n...\n");

    important("\n" + playerName + "...\n");

    narration("\nYou wanted to return to the past.\n");
    narration("\nYou wanted to hold on to the people and moments you missed.\n");

    narration("\nBut you forgot something...\n");

    narration("\nMemories are meant to be cherished, not lived in forever.\n");

    narration("\nYou had a choice.\n");
    narration("\nYou could have woken up.\n");
    narration("\nYou could have made new memories.\n");

    narration("\nBut you chose to stay.\n");

    narration("\nAnd now, the same day awaits you again.\n");

    important("\nGoodnight, " + playerName + ".\n");

    important("\nENDING 2: THE ETERNAL DREAM\n");
    important("\nTHE END.\n");

    exit(0);
}

bool livingRoomStory()
{
    // If the player has already encountered the clone
    if (livingRoomEncountered == true)
    {
        narration("\nYou enter the living room again...\n");
        narration("\nThe television is still playing its distorted images...\n");
        narration("\nThe sofa is empty now.\n");
        narration("\nYou decide to leave the room...\n");

        return true;
    }

    // First entrance
    narration("\nYou slowly enter the living room...\n");

    narration("\nThis room is darker than all the others.\n");

    narration("\nThe atmosphere feels heavy and unsettling.\n");

    narration("\nA television is playing in front of an old sofa.\n");

    narration("\nIts screen displays distorted images and strange animations.\n");

    narration("\nUnfamiliar voices emerge from its speakers...\n");

    narration("\nNothing on the screen seems to make any sense.\n");

    narration("\nYou suddenly notice someone sitting on the sofa.\n");

    narration("\nThey appear to be watching television...\n");

    narration("\nCompletely unaware of your presence.\n");

    narration("\nYou cannot clearly see their face from where you stand.\n");

    // Player's choice
    int choice;

    while (true)
    {
        instruction("\nWhat would you like to do?\n");

        instruction("\n1. Approach the person");
        instruction("\n2. Go back to the corridor");

        instruction("\n\nEnter your choice: ");

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');

            important("\nInvalid input! Please enter 1 or 2.\n");

            continue;
        }

        if (choice == 1)
        {
            break;
        }
        else if (choice == 2)
        {
            narration("\nYou decide not to approach the person.\n");

            narration("\nYou slowly turn around and return to the corridor...\n");

            return true;
        }
        else
        {
            important("\nInvalid choice! Please try again.\n");
        }
    }

    // Approaching the person
    narration("\nYou take a few hesitant steps towards the sofa...\n");

    narration("\nThe television continues playing its distorted images.\n");

    narration("\nYou slowly move closer...\n");

    narration("\nUntil you are standing directly in front of the person.\n");

    narration("\nYou look at their face...\n");

    narration("\nAnd suddenly, you freeze.\n");

    narration("\nIt is you.\n");

    narration("\nThe person sitting on the sofa looks exactly like you.\n");

    narration("\nBut something about them is terribly wrong.\n");

    narration("\nTheir eyes are completely black...\n");

    narration("\nTheir face is unnaturally pale...\n");

    narration("\nTheir expression is almost impossible to understand.\n");

    narration("\nYou take a step backwards, unable to believe what you are seeing.\n");

    // The player tries to escape
    narration("\nYou turn towards the door and try to leave...\n");

    narration("\nBut the door refuses to open.\n");

    narration("\nYou try again...\n");

    narration("\nNothing happens.\n");

    important("\nYOU CANNOT LEAVE.\n");

    narration("\nThe person on the sofa finally turns towards you.\n");

    narration("\nA faint smile appears on their face.\n");

    narration("\nThey have been waiting for you.\n");

    // Mark the encounter as completed
    
    // The clone begins speaking

    livingRoomEncountered = true;

    dialogue("\nClone: You're here, " + playerName + "...\n");

    dialogue("\nClone: Finally...\n");

    narration("\nYou stare at the figure in disbelief.\n");

    dialogue("\nYou: This can't be me... You're not me...\n");

    dialogue("\nClone: Yes, I AM.\n");

    dialogue("\nClone: I am you...\n");

    dialogue("\nClone: I am the strongest version of you.\n");

    dialogue("\n...\n");

    cin.get();

    
    // THE CLONE USES THE PLAYER'S PAST TO MANIPULATE THEM

    narration("\nThe clone takes a few steps closer.\n");

    dialogue("\nClone: Tell me something, " + playerName + "...\n");

    dialogue("\nClone: After your grandparents were gone, did things ever feel the same again?\n");

    dialogue("\nYou: What are you talking about...?\n");
    cin.get();

    dialogue("\nClone: The people who were supposed to care for you... Did they ever notice how much you were struggling?\n");

    narration("\nYou look away.\n");

    dialogue("\nYou: They had their own problems...\n");
    cin.get();

    dialogue("\nClone: Of course. There was always something more important, wasn't there?\n");

    dialogue("\nClone: And you? You learned to keep everything to yourself.\n");

    dialogue("\nYou: ...\n");
    cin.get();

    dialogue("\nClone: The house you returned to every day never really felt like home anymore.\n");

    dialogue("\nYou: Stop...\n");
    cin.get();

    dialogue("\nClone: Arguments, expectations, disappointment... You kept wishing things would be different.\n");

    narration("\nThe clone slowly walks around the room.\n");

    dialogue("\nClone: And ever since you lost the people who made you feel genuinely loved, you've been searching for that same feeling everywhere.\n");

    dialogue("\nClone: In other people. In their kindness. In the smallest gestures.\n");

    dialogue("\nYou: That's not true...\n");
    cin.get();

    narration("\nYour voice becomes quieter.\n");

    dialogue("\nClone: Isn't it?\n");

    dialogue("\nClone: Tell me, how many times did you wish someone would simply understand you without having to explain everything?\n");

    narration("\nYou lower your eyes.\n");

    dialogue("\nYou: ...\n");
    cin.get();

    dialogue("\nClone: You miss them, don't you?\n");

    narration("\nThe clone glances towards the television.\n");

    dialogue("\nClone: Your grandparents. The warmth of their home. The way you felt when you were with them.\n");

    dialogue("\nClone: You've spent so long searching for that feeling again.\n");

    narration("\nThe clone turns towards you.\n");

    dialogue("\nClone: But why keep searching when you can have it all back?\n");

    dialogue("\nYou: ...What do you mean?\n");
    cin.get();

    dialogue("\nClone: This is the only place where you have ever truly belonged.\n");

    dialogue("\nClone: No expectations. No disappointments. No one asking anything of you.\n");

    narration("\nSuddenly, the television goes silent.\n");

    narration("\nThe distorted images disappear from the screen.\n");

    narration("\nYou hear a faint sound coming from behind you...\n");

    narration("\nThe living room begins to change.\n");

    narration("\nThe furniture slowly returns to its original positions.\n");

    narration("\nThe darkness fades away, revealing a warm and familiar living room.\n");

    narration("\nEverything looks peaceful... almost perfect.\n");

    narration("\nYou notice two familiar figures standing near the sofa.\n");

    narration("\nYour grandparents...\n");

    narration("\nFor a moment, you forget everything else.\n");

    narration("\nBut then you notice something strange.\n");

    narration("\nTheir eyes are wider than usual.\n");

    narration("\nThey don't blink.\n");

    narration("\nThey simply stand there, smiling at you.\n");

    narration("\nTheir smiles never change.\n");

    dialogue("\nClone: See? They're here.\n");

    dialogue("\nClone: You can have those peaceful days with them again.\n");

    dialogue("\nClone: You can sit with them, talk to them, and relive every moment you thought you had lost.\n");

    dialogue("\nClone: You don't have to leave this time.\n");

    dialogue("\nClone: Stay here...\n");

    dialogue("\nClone: You do not need to wake up.\n");

    narration("\nYou look around the room...\n");

    narration("\nEverything feels familiar, but something about it is terribly wrong.\n");

    narration("\nThen it finally becomes clear.\n");

    important("\nTHIS IS A DREAM.\n");

    narration("\nNone of this is real...\n");

    narration("\nThe clone watches you silently, waiting for your answer.\n");

    // Final decision

    int finalChoice;

    while (true)
    {
        instruction("\nWhat do you choose?\n");

        instruction("\n1. This is a dream. I want to wake up.");

        instruction("\n2. This is my reality. I want to stay here forever.");

        instruction("\n\nEnter your choice: ");

        if (!(cin >> finalChoice))
        {
            cin.clear();
            cin.ignore(1000, '\n');

            important("\nInvalid input! Please enter 1 or 2.\n");

            continue;
        }

        if (finalChoice == 1)
        {
            endingOne();
            break;
        }
        else if (finalChoice == 2)
        {
            endingTwo();
            break;
        }
        else
        {
            important("\nInvalid choice! Please try again.\n");
        }
    }

    return false;

}




void basementStory()
{
    narration("\nYou slowly look around the basement...\n");

    narration("\nThe room is filled with old, dusty objects.\n");

    narration("\nYou notice a few forgotten toys scattered across the floor.\n");

    narration("\nSome of them look strangely familiar...\n");

    narration("\nAs if you had played with them a long time ago.\n");

    narration("\nYou move further inside and notice several photo frames hanging on the wall.\n");

    narration("\nYou pick one of them up...\n");

    narration("\nThe photograph shows you standing with a group of people.\n");

    narration("\nYou recognize yourself immediately.\n");
    dialogue("\nIt's... ME...\n");
    cin.get();

    narration("\nBut something is terribly wrong.\n");

    narration("\nEvery other face in the photograph has been covered in black.\n");

    narration("\nYou examine another photograph...\n");

    narration("\nThe same thing.\n");

    narration("\nYour face is perfectly visible, while everyone else's identity has been erased.\n");

    narration("\nYou slowly put the photograph back.\n");

    narration("\nA strange feeling tells you that you should leave...\n");

    narration("\nThen, something catches your attention.\n");

    narration("\nThere are words written across the far wall.\n");

    important("\nYOU WEREN'T MEANT TO BE HERE.\n");

    narration("\nYou stare at the words, trying to understand who wrote them.\n");

    narration("\nBut you notice something even stranger...\n");

    narration("\nThe writing looks old, yet the letters seem freshly scratched into the wall.\n");

    important("\nYou feel that someone doesn't want you exploring this place.\n");
}

//Temporary room functions 

void room1()
{
    narration("\nYou entered the Original Bedroom.\n");
    roomNavigation(1);
}

void kitchen()
{
    narration("\nYou entered the Kitchen.\n");
    roomNavigation(2);
}

void livingRoom()
{
    narration("\nYou entered the Living Room.\n");
    roomNavigation(3);
}

void basement()
{
    string enteredCode;

    // Ask for the code only if the basement is still locked
    while (basementUnlocked == false)
    {
        narration("\nYou approach the basement door...\n");
        narration("\nA heavy lock is attached to it.\n");

        instruction("\nEnter the six-digit code: ");

        cin >> enteredCode;

        if (enteredCode == "903472")
        {
            basementUnlocked = true;

            narration("\nA clicking sound comes from the lock...\n");
            narration("\nThe basement door slowly opens...\n");

            important("\nBASEMENT UNLOCKED.\n");
            break;
        }
        else
        {
            important("\nIncorrect code!\n");
            narration("\nThe basement remains locked.\n");
            instruction("\nYou can try again.\n");
        }
    }

    narration("\nYou enter the Basement...\n");

    roomNavigation(4);
}



int main()
{
    int choice;

    while (true)
    {
        system("cls");

        typewriter("================================\n");
        typewriter("             ROOM: 0\n");
        typewriter("================================\n");

        typewriter("A place where your soul is always\n");
        typewriter("wandering restlessly.\n\n");

        typewriter("1. START GAME\n");
        typewriter("2. SETTINGS\n");
        typewriter("3. QUIT\n");

        typewriter("\nEnter your choice: ");
        cin >> choice;

        switch (choice)
        {
            case 1:
                startGame();
                break;

            case 2:
                typewriter("\nOpening settings...\n");
                settings();
                break;

            
            case 3:
                // Display exit message before closing the game
                important("\nYou are leaving ROOM: 0...\n");

                // Display a final message
                narration("Some doors are better left unopened.\n");

                // Terminate the entire program successfully
                return 0;

            default:
                typewriter("\nInvalid choice!\n");
                break;
        }
    }

    return 0;
}

// C++/SDL3 port of eliza.py
// Original by Joe Strout, with updates by Jeff Epler
// and Jez Higgins: https://github.com/jezhiggins/eliza.py
// Copyright (c) 2002-2017 JezUK Ltd, Joe Strout, Jeff Epler
// MIT License - see LICENSE

#include <SDL3/SDL.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// ---------------- Patterns & Responses ----------------
struct PatternResponse
{
    std::regex pattern;
    std::vector<std::string> responses;
};

std::vector<PatternResponse> gPats = {
    {std::regex("I need (.*)", std::regex_constants::icase),
     {"Why do you need %1?", "Would it really help you to get %1?", "Are you sure you need %1?"}},

    {std::regex("Why don'?t you ([^\\?]*)\\??", std::regex_constants::icase),
     {"Do you really think I don't %1?", "Perhaps eventually I will %1.", "Do you really want me to %1?"}},

    {std::regex("Why can'?t I ([^\\?]*)\\??", std::regex_constants::icase),
     {"Do you think you should be able to %1?", "If you could %1, what would you do?", "I don't know -- why can't you %1?", "Have you really tried?"}},

    {std::regex("I can'?t (.*)", std::regex_constants::icase),
     {"How do you know you can't %1?", "Perhaps you could %1 if you tried.", "What would it take for you to %1?"}},

    {std::regex("I am (.*)", std::regex_constants::icase),
     {"Did you come to me because you are %1?", "How long have you been %1?", "How do you feel about being %1?"}},

    {std::regex("I'?m (.*)", std::regex_constants::icase),
     {"How does being %1 make you feel?", "Do you enjoy being %1?", "Why do you tell me you're %1?", "Why do you think you're %1?"}},

    {std::regex("Are you ([^\\?]*)\\??", std::regex_constants::icase),
     {"Why does it matter whether I am %1?", "Would you prefer it if I were not %1?", "Perhaps you believe I am %1.", "I may be %1 -- what do you think?"}},

    {std::regex("What (.*)", std::regex_constants::icase),
     {"Why do you ask?", "How would an answer to that help you?", "What do you think?"}},

    {std::regex("How (.*)", std::regex_constants::icase),
     {"How do you suppose?", "Perhaps you can answer your own question.", "What is it you're really asking?"}},

    {std::regex("Because (.*)", std::regex_constants::icase),
     {"Is that the real reason?", "What other reasons come to mind?", "Does that reason apply to anything else?", "If %1, what else must be true?"}},

    {std::regex("(.*) sorry (.*)", std::regex_constants::icase),
     {"There are many times when no apology is needed.", "What feelings do you have when you apologize?"}},

    {std::regex("Hello(.*)", std::regex_constants::icase),
     {"Hello... I'm glad you could drop by today.", "Hi there... how are you today?", "Hello, how are you feeling today?"}},

    {std::regex("I think (.*)", std::regex_constants::icase),
     {"Do you doubt %1?", "Do you really think so?", "But you're not sure %1?"}},

    {std::regex("(.*) friend (.*)", std::regex_constants::icase),
     {"Tell me more about your friends.", "When you think of a friend, what comes to mind?", "Why don't you tell me about a childhood friend?"}},

    {std::regex("Yes", std::regex_constants::icase),
     {"You seem quite sure.", "OK, but can you elaborate a bit?"}},

    {std::regex("(.*) computer(.*)", std::regex_constants::icase),
     {"Are you really talking about me?", "Does it seem strange to talk to a computer?", "How do computers make you feel?", "Do you feel threatened by computers?"}},

    {std::regex("Is it (.*)", std::regex_constants::icase),
     {"Do you think it is %1?", "Perhaps it's %1 -- what do you think?", "If it were %1, what would you do?", "It could well be that %1."}},

    {std::regex("It is (.*)", std::regex_constants::icase),
     {"You seem very certain.", "If I told you that it probably isn't %1, what would you feel?"}},

    {std::regex("Can you ([^\\?]*)\\??", std::regex_constants::icase),
     {"What makes you think I can't %1?", "If I could %1, then what?", "Why do you ask if I can %1?"}},

    {std::regex("Can I ([^\\?]*)\\??", std::regex_constants::icase),
     {"Perhaps you don't want to %1.", "Do you want to be able to %1?", "If you could %1, would you?"}},

    {std::regex("You are (.*)", std::regex_constants::icase),
     {"Why do you think I am %1?", "Does it please you to think that I'm %1?", "Perhaps you would like me to be %1.", "Perhaps you're really talking about yourself?"}},

    {std::regex("You'?re (.*)", std::regex_constants::icase),
     {"Why do you say I am %1?", "Why do you think I am %1?", "Are we talking about you, or me?"}},

    {std::regex("I don'?t (.*)", std::regex_constants::icase),
     {"Don't you really %1?", "Why don't you %1?", "Do you want to %1?"}},

    {std::regex("I feel (.*)", std::regex_constants::icase),
     {"Good, tell me more about these feelings.", "Do you often feel %1?", "When do you usually feel %1?", "When you feel %1, what do you do?"}},

    {std::regex("I have (.*)", std::regex_constants::icase),
     {"Why do you tell me that you've %1?", "Have you really %1?", "Now that you have %1, what will you do next?"}},

    {std::regex("I would (.*)", std::regex_constants::icase),
     {"Could you explain why you would %1?", "Why would you %1?", "Who else knows that you would %1?"}},

    {std::regex("Is there (.*)", std::regex_constants::icase),
     {"Do you think there is %1?", "It's likely that there is %1.", "Would you like there to be %1?"}},

    {std::regex("My (.*)", std::regex_constants::icase),
     {"I see, your %1.", "Why do you say that your %1?", "When your %1, how do you feel?"}},

    {std::regex("You (.*)", std::regex_constants::icase),
     {"We should be discussing you, not me.", "Why do you say that about me?", "Why do you care whether I %1?"}},

    {std::regex("Why (.*)", std::regex_constants::icase),
     {"Why don't you tell me the reason why %1?", "Why do you think %1?"}},

    {std::regex("I want (.*)", std::regex_constants::icase),
     {"What would it mean to you if you got %1?", "Why do you want %1?", "What would you do if you got %1?", "If you got %1, then what would you do?"}},

    {std::regex("(.*) mother(.*)", std::regex_constants::icase),
     {"Tell me more about your mother.", "What was your relationship with your mother like?", "How do you feel about your mother?", "How does this relate to your feelings today?", "Good family relations are important."}},

    {std::regex("(.*) father(.*)", std::regex_constants::icase),
     {"Tell me more about your father.", "How did your father make you feel?", "How do you feel about your father?", "Does your relationship with your father relate to your feelings today?", "Do you have trouble showing affection with your family?"}},

    {std::regex("(.*) child(.*)", std::regex_constants::icase),
     {"Did you have close friends as a child?", "What is your favorite childhood memory?", "Do you remember any dreams or nightmares from childhood?", "Did the other children sometimes tease you?", "How do you think your childhood experiences relate to your feelings today?"}},

    {std::regex("(.*)\\?", std::regex_constants::icase),
     {"Why do you ask that?", "Please consider whether you can answer your own question.", "Perhaps the answer lies within yourself?", "Why don't you tell me?"}},

    {std::regex("quit", std::regex_constants::icase),
     {"Thank you for talking with me. Good-bye.", "Good-bye.", "Thank you, that will be $150. Good-bye and have a good day!"}},

    {std::regex("(.*)", std::regex_constants::icase),
     {"Please tell me more.", "Let's change focus a bit... Tell me about your family.", "Can you elaborate on that?", "Why do you say that %1?", "I see.", "Very interesting.", "%1.", "I see. And what does that tell you?", "How does that make you feel?", "How do you feel when you say that?"}}};

// ---------------- Reflections ----------------
std::vector<std::pair<std::string, std::string>> gReflections = {
    {"am", "are"}, {"was", "were"}, {"i", "you"}, {"i'd", "you would"}, {"i've", "you have"}, {"i'll", "you will"}, {"my", "your"}, {"are", "am"}, {"you've", "I have"}, {"you'll", "I will"}, {"your", "my"}, {"yours", "mine"}, {"you", "me"}, {"me", "you"}};

// ---------------- Utilities ----------------
std::string translate(const std::string &text)
{
    std::stringstream ss(text);
    std::string word;
    std::string result;
    while (ss >> word)
    {
        bool replaced = false;
        for (auto &r : gReflections)
        {
            if (word == r.first)
            {
                result += r.second + " ";
                replaced = true;
                break;
            }
        }
        if (!replaced)
            result += word + " ";
    }
    if (!result.empty())
        result.pop_back();
    return result;
}

// ---------------- Eliza ----------------
std::string elizaRespond(const std::string &input)
{
    for (auto &pr : gPats)
    {
        std::smatch match;
        if (std::regex_match(input, match, pr.pattern))
        {
            auto &responses = pr.responses;
            std::string response = responses[std::rand() % responses.size()];
            size_t pos = response.find("%1");
            if (pos != std::string::npos && match.size() > 1)
            {
                std::string replacement = translate(match[1].str());
                response.replace(pos, 2, replacement);
            }
            return response;
        }
    }
    return "I'm not sure I understand you fully.";
}

// ---------------- App State ----------------
struct AppState
{
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;

    bool running = true;
    std::string currentInput;
    std::vector<std::string> messages;
};

static AppState gApp;

void drawDebugText(const std::string &text, float x, float y, float scale, SDL_Color color)
{
    if (text.empty())
        return;

    SDL_SetRenderScale(gApp.renderer, scale, scale);
    SDL_SetRenderDrawColor(gApp.renderer, color.r, color.g, color.b, color.a);
    SDL_RenderDebugText(gApp.renderer, x / scale, y / scale, text.c_str());
    SDL_SetRenderScale(gApp.renderer, 1.0f, 1.0f);
}

void cleanup()
{
    if (gApp.window)
        SDL_StopTextInput(gApp.window);
    if (gApp.renderer)
    {
        SDL_DestroyRenderer(gApp.renderer);
        gApp.renderer = nullptr;
    }
    if (gApp.window)
    {
        SDL_DestroyWindow(gApp.window);
        gApp.window = nullptr;
    }
    SDL_Quit();
}

void resetSession()
{
    gApp.messages.clear();
    gApp.currentInput.clear();
    gApp.running = true;
}

void step()
{
    SDL_Event ev;
    while (SDL_PollEvent(&ev))
    {
        if (ev.type == SDL_EVENT_QUIT)
        {
#ifdef __EMSCRIPTEN__
            resetSession();
#else
            gApp.running = false;
#endif
        }
        else if (ev.type == SDL_EVENT_KEY_DOWN)
        {
            if (ev.key.key == SDLK_BACKSPACE)
            {
                if (!gApp.currentInput.empty())
                    gApp.currentInput.pop_back();
            }
            else if (ev.key.key == SDLK_RETURN || ev.key.key == SDLK_KP_ENTER)
            {
                if (!gApp.currentInput.empty())
                {
                    gApp.messages.push_back("You: " + gApp.currentInput);
                    std::string response = elizaRespond(gApp.currentInput);
                    gApp.messages.push_back("Eliza: " + response);
                    gApp.currentInput.clear();

                    if (response.find("Good-bye") != std::string::npos)
                    {
#ifdef __EMSCRIPTEN__
                        resetSession();
#else
                        gApp.running = false;
#endif
                    }
                }
            }
        }
        else if (ev.type == SDL_EVENT_TEXT_INPUT)
        {
            if (ev.text.text)
            {
                for (const char *p = ev.text.text; *p != '\0'; ++p)
                {
                    unsigned char ch = static_cast<unsigned char>(*p);
                    if (ch < 128 && ch >= 32)
                    {
                        gApp.currentInput += static_cast<char>(ch);
                    }
                }
            }
        }
    }

    // Clear background: rgb(10, 10, 30)
    SDL_SetRenderDrawColor(gApp.renderer, 10, 10, 30, 255);
    SDL_RenderClear(gApp.renderer);

    // Draw last 20 messages using SDL3 built-in debug font (8x8 base * 2.0 = 16px)
    SDL_Color white{255, 255, 255, 255};
    SDL_Color cyan{0, 255, 255, 255};

    constexpr float scale = 2.0f;
    constexpr float lineHeight = 8.0f * scale + 4.0f;

    int total = static_cast<int>(gApp.messages.size());
    int start = std::max(0, total - 20);
    float y = 10.0f;

    for (int i = start; i < total; ++i)
    {
        drawDebugText(gApp.messages[i], 10.0f, y, scale, white);
        y += lineHeight;
    }

    // Draw input line at y = 370 (matching original position)
    drawDebugText("> " + gApp.currentInput, 10.0f, 370.0f, scale, cyan);

    SDL_RenderPresent(gApp.renderer);

#ifdef __EMSCRIPTEN__
    // Keep the Emscripten main loop alive; sessions reset cleanly on quit.
#else
    SDL_Delay(16); // ~60 FPS cap
#endif
}

// ---------------- Main ----------------
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
        return 1;
    }

    if (!SDL_CreateWindowAndRenderer("SDL3 Eliza Chat", 1280, 720, 0, &gApp.window, &gApp.renderer))
    {
        std::cerr << "Window/Renderer creation failed: " << SDL_GetError() << "\n";
        cleanup();
        return 1;
    }

    SDL_StartTextInput(gApp.window);

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(step, 0, 1);
#else
    while (gApp.running)
    {
        step();
    }
    cleanup();
#endif

    return 0;
}
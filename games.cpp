#include "games.h"

void showGames (const json& allWords) {
    std::string input;
    do {
        std::system("clear");
        std::cout << "Select which game you want to play:\n";
        std::cout << "   1. Multiple Choice\n";
        std::cout << "   2. Multiplayer (against bots)\n";
        std::cout << "   3. Matching Words\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
        if (input == "1") playMultipleChoice(chooseTopic(allWords));
        else if (input == "2") playMultiplayer(chooseTopic(allWords));
        else if (input == "3") playMatchingWords(chooseTopic(allWords));
    } while (input != "0");
}

json chooseTopic(const json& allWords) {
    json words;
    std::string currentTopic = "all";
    std::vector<std::string> topics;
    for (const auto& [uuid, word] : allWords.items()) {
        if (!word["topic"].is_null() && std::find(topics.begin(), topics.end(), word["topic"].get<std::string>()) == topics.end()) {
            topics.push_back(word["topic"]);
        }
    }
    // Displaying topic selection until user exits:
    std::string input;
    do {
        std::system("clear");
        std::cout << "Select a topic to continue:\n";
        for (int i = 0; i < topics.size(); i++) {
            std::cout << "   " << i+1 << ". " << topics[i] << "\n";
        }
        std::cout << "   " << topics.size()+1 << ". Select all\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
        if (input == "0") return words;
        int choice = toNumber(input);
        if (choice < 1 || choice > topics.size()+1) continue;
        else if (choice < topics.size()+1) {
            currentTopic = topics[choice-1];
        } else currentTopic = "all";
        return words = selectWords(allWords, currentTopic);
    } while (input != "0");
    return words;
}

// ###################################
// Helpers
// ###################################
int chooseMode() {
    std::string input;
    do {
        std::system("clear");
        std::cout << "Choose question type:\n";
        std::cout << "   1. Word -> Definition\n";
        std::cout << "   2. Definition -> Word\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
    } while (input != "0" && input != "1" && input != "2");
    return toNumber(input);
}

// mode 1: prompt is the word, options are definitions. mode 2: the opposite
std::string wordText(const json& word, int mode, bool isPrompt) {
    bool showWord = (mode == 1) == isPrompt;
    if (showWord) return word["word"].get<std::string>();
    return word["definitions"][0].get<std::string>();
}

void recordAnswer(const std::string& uuid, bool correct, int score, int streak) {
    updateWordStats(user_data, uuid, correct);
    if (!correct) return;
    updateUserStats(user_data, 1);
    if (score > user_data["gameHistory"]["bestScore"].get<int>()) {
        updateGameHistory(user_data, "bestScore");
    }
    if (streak > user_data["gameHistory"]["longestCorrectAnswerStreak"].get<int>()) {
        updateGameHistory(user_data, "longestCorrectAnswerStreak");
    }
}

void finishGame() {
    updateGameHistory(user_data, "totalGamesPlayed");
    saveGameData(user_data, SAVED_DATA_PATH);
}

void waitForEnter() {
    std::cout << "Press Enter to continue...";
    std::cin.ignore(10000, '\n');
    std::cin.get();
}

// ###################################
// Games
// ###################################
void playMultipleChoice(const json& words) {
    if (words.empty()) return;
    if (words.size() < 10) {
        std::cout << "Not enough words available to play this game\n";
        waitForEnter();
        return;
    }
    int mode = chooseMode();
    if (mode == 0) return;

    std::vector<Question> quiz = selectQuestions(words);
    int score = 0, streak = 0;
    for (int i = 0; i < quiz.size(); i++) {
        const Question& q = quiz[i];
        std::system("clear");
        std::cout << "Question " << i+1 << "/" << quiz.size() << "   Score: " << score << "\n\n";
        std::cout << wordText(words[q.correcctUUID], mode, true) << "\n\n";
        for (int j = 0; j < q.uuids.size(); j++) {
            std::cout << "   " << j+1 << ". " << wordText(words[q.uuids[j]], mode, false) << '\n';
        }
        std::cout << tild;
        std::string input;
        std::cin >> input;
        int answer = toNumber(input);
        bool correct = answer >= 1 && answer <= q.uuids.size() && q.uuids[answer-1] == q.correcctUUID;
        if (correct) {
            score++;
            streak++;
            std::cout << "Correct!\n";
        } else {
            streak = 0;
            std::cout << "Wrong! Answer: " << wordText(words[q.correcctUUID], mode, false) << '\n';
        }
        recordAnswer(q.correcctUUID, correct, score, streak);
        waitForEnter();
    }
    std::system("clear");
    std::cout << "Game over! Your score: " << score << "/" << quiz.size() << '\n';
    finishGame();
    std::cout << "Press Enter to continue...";
    std::cin.get();
}

void playMultiplayer(const json& words) {
    if (words.empty()) return;
    if (words.size() < 10) {
        std::cout << "Not enough words available to play this game\n";
        waitForEnter();
        return;
    }
    std::string difficultyInput;
    do {
        std::system("clear");
        std::cout << "Select difficulty:\n";
        std::cout << "   1. Easy\n";
        std::cout << "   2. Medium\n";
        std::cout << "   3. Hard\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> difficultyInput;
    } while (difficultyInput != "0" && difficultyInput != "1" && difficultyInput != "2" && difficultyInput != "3");
    if (difficultyInput == "0") return;
    int difficulty = toNumber(difficultyInput);
    int mode = chooseMode();
    if (mode == 0) return;

    // Index = difficulty-1
    int chanceMin[] = {30, 45, 65}; // bot chance is chanceMin + 0..20 %
    int timeMin[] = {12, 6, 4};
    int timeMax[] = {18, 12, 6};
    std::vector<std::string> names = {"Alex", "Sam", "Max"};
    std::vector<Bot> bots;
    for (const std::string& name : names) {
        Bot b;
        b.name = name;
        b.correctChance = chanceMin[difficulty-1] + rand() % 21;
        b.minTime = timeMin[difficulty-1];
        b.maxTime = timeMax[difficulty-1];
        bots.push_back(b);
    }

    std::vector<Question> quiz = selectQuestions(words);
    int playerScore = 0, correctCount = 0, streak = 0;
    std::cout << std::fixed << std::setprecision(1);
    for (int i = 0; i < quiz.size(); i++) {
        const Question& q = quiz[i];
        std::system("clear");
        std::cout << "Question " << i+1 << "/" << quiz.size() << "   You: " << playerScore;
        for (const Bot& bot : bots) std::cout << "   " << bot.name << ": " << bot.score;
        std::cout << "\n\n" << wordText(words[q.correcctUUID], mode, true) << "\n\n";
        for (int j = 0; j < q.uuids.size(); j++) {
            std::cout << "   " << j+1 << ". " << wordText(words[q.uuids[j]], mode, false) << '\n';
        }
        std::cout << tild;
        auto start = std::chrono::steady_clock::now();
        std::string input;
        std::cin >> input;
        double playerTime = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

        int answer = toNumber(input);
        bool correct = answer >= 1 && answer <= q.uuids.size() && q.uuids[answer-1] == q.correcctUUID;
        double fastestTime = 1000;
        if (correct) {
            playerScore++;
            correctCount++;
            streak++;
            fastestTime = playerTime;
            std::cout << "\nYou: correct (" << playerTime << "s)\n";
        } else {
            streak = 0;
            std::cout << "\nYou: wrong (" << playerTime << "s). Answer: " << wordText(words[q.correcctUUID], mode, false) << '\n';
        }
        recordAnswer(q.correcctUUID, correct, correctCount, streak);

        Bot* fastestBot = nullptr;
        for (Bot& bot : bots) {
            bool botCorrect = rand() % 100 < (100-bot.correctChance);
            int botTime = bot.minTime + rand() % (bot.maxTime - bot.minTime + 1);
            std::cout << bot.name << ": " << (botCorrect ? "correct" : "wrong") << " (" << botTime << "s)\n";
            if (botCorrect) {
                bot.score++;
                if (botTime < fastestTime) {
                    fastestTime = botTime;
                    fastestBot = &bot;
                }
            }
        }
        // Fastest correct answer gets +1 bonus
        if (fastestBot != nullptr) {
            fastestBot->score++;
            std::cout << "Fastest: " << fastestBot->name << " (+1 bonus)\n";
        } else if (correct) {
            playerScore++;
            std::cout << "Fastest: You (+1 bonus)\n";
        }
        waitForEnter();
    }

    std::system("clear");
    std::cout << "Final scores:\n";
    std::cout << "   You: " << playerScore << '\n';
    std::string winner = "You";
    int best = playerScore;
    for (const Bot& bot : bots) {
        std::cout << "   " << bot.name << ": " << bot.score << '\n';
        if (bot.score > best) {
            best = bot.score;
            winner = bot.name;
        }
    }
    std::cout << (winner == "You" ? "You win!" : winner + " wins!") << '\n';
    finishGame();
    std::cout << "Press Enter to continue...";
    std::cin.get();
}

void playMatchingWords(const json& words) {
    if (words.empty()) return;
    int sizes[] = {7, 10, 15};
    std::string input;
    do {
        std::system("clear");
        std::cout << "How many words do you want to match:\n";
        std::cout << "   1. 7\n";
        std::cout << "   2. 10\n";
        std::cout << "   3. 15\n";
        std::cout << "   0. Go back\n";
        std::cout << tild;
        std::cin >> input;
    } while (input != "0" && input != "1" && input != "2" && input != "3");
    if (input == "0") return;
    int count = sizes[toNumber(input)-1];
    if (words.size() <= count) {
        std::cout << "Not enough words available to play this game\n";
        waitForEnter();
        return;
    }

    std::vector<Question> picked = selectQuestions(words, count, 1); // 1 option = only the word itself
    // Shuffled order of definitions
    std::vector<int> order;
    for (int i = 0; i < count; i++) order.push_back(i);
    for (int i = 0; i < count; i++) {
        int r = rand() % count;
        int temp = order[i];
        order[i] = order[r];
        order[r] = temp;
    }

    std::vector<bool> matched(count, false);
    int matchedCount = 0, mistakes = 0, streak = 0;
    while (matchedCount < count) {
        std::system("clear");
        std::cout << "Match words with definitions (e.g. 1 c), 0 to quit\n";
        std::cout << "Matched: " << matchedCount << "/" << count << "   Mistakes: " << mistakes << "\n\n";
        for (int i = 0; i < count; i++) {
            if (!matched[i]) {
                std::cout << "   " << i+1 << ". " << words[picked[i].correcctUUID]["word"].get<std::string>() << '\n';
            }
        }
        std::cout << '\n';
        for (int j = 0; j < count; j++) {
            if (!matched[order[j]]) {
                std::cout << "   " << char('a' + j) << ") " << words[picked[order[j]].correcctUUID]["definitions"][0].get<std::string>() << '\n';
            }
        }
        std::cout << tild;
        std::string numInput, letter;
        std::cin >> numInput;
        if (numInput == "0") break;
        std::cin >> letter;
        int num = toNumber(numInput);
        int j = letter.size() == 1 ? letter[0] - 'a' : -1;
        if (num < 1 || num > count || j < 0 || j >= count || matched[num-1] || matched[order[j]]) continue;

        bool correct = order[j] == num-1;
        if (correct) {
            matched[num-1] = true;
            matchedCount++;
            streak++;
        } else {
            mistakes++;
            streak = 0;
            std::cout << "Not a match!\n";
        }
        recordAnswer(picked[num-1].correcctUUID, correct, matchedCount, streak);
        if (!correct) waitForEnter();
    }

    std::system("clear");
    std::cout << "Game over! Matched " << matchedCount << "/" << count << " with " << mistakes << " mistakes\n";
    finishGame();
    waitForEnter();
}

json selectWords(const json& allWords, const std::string currentTopic) {
    json words;
    if (currentTopic == "all") {
        return allWords;
    } else {
        for (const auto& [uuid, word] : allWords.items()) {
            if (!word["topic"].is_null() && word["topic"] == currentTopic) {
                words[uuid] = word;
            }
        }
    }
    return words;
}

std::vector<Question> selectQuestions(const json& words, int count, int optionCount) { // i.e. 4 options vs 6 options
    std::vector<Question> quiz;
    if (words.size() >= count && words.size() > optionCount) {
        std::vector<std::string> allUUIDs;
        for (const auto& [uuid, word] : words.items()) {
            allUUIDs.push_back(uuid);
        }
        // Getting actual (random) questions
        std::vector<std::string> correctUUIDs;
        for (int i = 0; i < count; i++) {
            Question q;

            // Getting one correct question ID to start
            int r = rand() % allUUIDs.size();
            while (std::find(correctUUIDs.begin(), correctUUIDs.end(), allUUIDs[r]) != correctUUIDs.end()) { // Loop until current question id cannot be found withing previous word UUIDs
                r = rand() % allUUIDs.size();
            }
            correctUUIDs.push_back(allUUIDs[r]);
            q.correcctUUID = allUUIDs[r];
            q.uuids.push_back(allUUIDs[r]);

            // Getting Distractor questions
            for (int j = 0; j < optionCount-1; j++) { // for 4 optionCount, we get 3 distractors
                int rD = rand() % allUUIDs.size(); // random num for Distractor
                while (std::find(q.uuids.begin(), q.uuids.end(), allUUIDs[rD]) != q.uuids.end()) { // Loop until current distractor is not found within question UUIDs list
                    rD = rand() % allUUIDs.size();
                }
                q.uuids.push_back(allUUIDs[rD]);
            }
            // Shuffle questions + distractors
            for (int j = 0; j < q.uuids.size(); j++) {
                int r = rand() % q.uuids.size();
                std::string temp = q.uuids[j];
                q.uuids[j] = q.uuids[r];
                q.uuids[r] = temp;
            }
            quiz.push_back(q);
        }
    } else {
        std::cout << "Not enough words found for the game\n";
    }
    return quiz;
}

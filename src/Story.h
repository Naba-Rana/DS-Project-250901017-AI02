#pragma once

// One story record (one row of the dataset)
struct Story {
    int  storyId;
    int  userId;
    int  postTime;   // minutes since the start of the data window
    int  views;
    char status;     // 'A' = active, 'E' = expired
};

const int EXPIRY_MINUTES = 24 * 60;   // a story lives for 24 hours